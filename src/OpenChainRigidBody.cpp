#include "OpenChainRigidBody.hpp"

#include "urdf_parser/urdf_parser.h"

#include "gfx/DrawableSpheroid.hpp"
#include "gfx/DrawableCuboid.hpp"
#include "gfx/DrawableCylinder.hpp"
#include "gfx/AssimpModel.hpp"

#include <filesystem>

using namespace bolt;

namespace ocrb {

math::Vector3f urdf2bolt(const urdf::Vector3& pos) {
    return math::Vector3f(pos.x, pos.y, pos.z);
}

math::Quatf urdf2bolt(const urdf::Rotation& rot) {
    return math::Quatf(rot.x, rot.y, rot.z, rot.w);
}

static bool resolveFilename(const std::string& filename, const std::string& urdfPath, std::string& out) {
    namespace fs = std::filesystem;

    fs::path candidate;

    if (fs::path(filename).is_absolute()) {
        candidate = fs::path(filename);
    } else {
        // Take parent directory of urdfPath (assuming urdfPath is a file)
        fs::path urdfDir = fs::path(urdfPath).parent_path();
        candidate = urdfDir / filename;
    }
    out = candidate.lexically_normal().string();

    if (fs::exists(candidate)) {
        return true;
    } else {
        return false;
    }
}

RevoluteJoint::RevoluteJoint(bolt::math::Matrix44f origin, bolt::math::Vector3f axis) : mOrigin(origin), mAxis(axis) {
 }

math::Matrix44f RevoluteJoint::getMatrix() const {
    math::Matrix44f rot;
    rot.setIdentity();
    math::Vector3f axisNorm = mAxis.normalized();
    rot.setRotation(axisNorm, mValue);
    return mOrigin * rot;
}

PrismaticJoint::PrismaticJoint(bolt::math::Matrix44f origin, bolt::math::Vector3f axis) : mOrigin(origin), mAxis(axis) { }

math::Matrix44f PrismaticJoint::getMatrix() const {
    math::Matrix44f t;
    t.setIdentity();
    math::Vector3f axisNorm = mAxis.normalized();
    t.setTranslation(axisNorm * mValue);
    return mOrigin * t;
}

FixedJoint::FixedJoint(bolt::math::Matrix44f origin) : mOrigin(origin) { }

math::Matrix44f FixedJoint::getMatrix() const {
    return mOrigin;
}

void Link::updateWorldTransforms(bool parentDirty) {
    if (mJoint && mJoint->mDirty) {
        setMtx(mJoint->getMatrix());
        mJoint->mDirty = false;
    }

    SceneNode::updateWorldTransforms(parentDirty);
}

Robot::~Robot() {
    for (const auto& l : mLinks) {
        delete l;
    }
    for (auto* v : mVisuals) {
        delete v;
    }
    for (const auto& j : mJoints) {
        delete j.second;
    }
}

void Robot::setJointValue(const std::string& name, float value) {
    mJoints.at(name)->setValue(value);
}

float Robot::getJointValue(const std::string& name) const {
    return mJoints.at(name)->getValue();
}

bool Robot::attachJoint(urdf::JointSharedPtr joint, Link* link) {
    Joint* j;
    switch (joint->type)
    {
    case urdf::Joint::REVOLUTE: {
        bolt::math::Matrix44f mat;
        mat.setIdentity();
        mat.setTranslation(urdf2bolt(joint->parent_to_joint_origin_transform.position));
        mat.setRotation(urdf2bolt(joint->parent_to_joint_origin_transform.rotation));
        j = new RevoluteJoint(mat, urdf2bolt(joint->axis));
        break;
    }
    
    case urdf::Joint::PRISMATIC: {
        bolt::math::Matrix44f mat;
        mat.setIdentity();
        mat.setTranslation(urdf2bolt(joint->parent_to_joint_origin_transform.position));
        mat.setRotation(urdf2bolt(joint->parent_to_joint_origin_transform.rotation));
        j = new PrismaticJoint(mat, urdf2bolt(joint->axis));
        break;
    }
    
    case urdf::Joint::FIXED: {
        bolt::math::Matrix44f mat;
        mat.setIdentity();
        mat.setTranslation(urdf2bolt(joint->parent_to_joint_origin_transform.position));
        mat.setRotation(urdf2bolt(joint->parent_to_joint_origin_transform.rotation));
        j = new FixedJoint(mat);
        break;
    }
    
    default:
        PANIC("Unsupported joint type %d", joint->type);
        return false;
    }

    link->setJoint(j);
    mJoints.insert({joint->name, j});
    return true;
}

bool Robot::attachVisual(urdf::VisualSharedPtr v, gfx::SceneNode* parent, std::string urdfPath) {
    urdf::GeometrySharedPtr geom = v->geometry;
    gfx::SceneNode* visual;
    switch (geom->type)
    {
    case urdf::Geometry::SPHERE: {
        double radius = urdf::static_pointer_cast<urdf::Sphere>(geom)->radius;
        visual = new gfx::DrawableSpheroid(radius, radius, radius);
        break;
    }
    
    case urdf::Geometry::BOX: {
        urdf::Vector3 dims = urdf::static_pointer_cast<urdf::Box>(geom)->dim;
        visual = new gfx::DrawableCuboid(dims.x, dims.y, dims.z);
        break;
    }
    
    case urdf::Geometry::CYLINDER: {
        double length = urdf::static_pointer_cast<urdf::Cylinder>(geom)->length;
        double radius = urdf::static_pointer_cast<urdf::Cylinder>(geom)->radius;
        visual = new gfx::DrawableCylinder(length, radius);
        break;
    }
    
    case urdf::Geometry::MESH: {
        std::string filename;
        bool found = resolveFilename(urdf::static_pointer_cast<urdf::Mesh>(geom)->filename, urdfPath, filename);
        RUNTIME_ASSERT(found, ("Could not find file " + filename).c_str());
        visual = new gfx::AssimpModel(filename.c_str()); // TODO: take scale into account
        static_cast<gfx::AssimpModel*>(visual)->load();
        break;
    }
    
    default:
        PANIC("Unsupported visual geometry type %d", geom->type);
        return false;
    }

    if (v->material && geom->type != urdf::Geometry::MESH) {
        urdf::Color color = v->material->color;
        static_cast<gfx::PhongDrawable*>(visual)->setColor(gfx::Color(color.r, color.g, color.b, color.a));
    }

    parent->addChild(visual);
    visual->setTranslation(urdf2bolt(v->origin.position));
    visual->setRotation(urdf2bolt(v->origin.rotation));

    mVisuals.push_back(visual);

    return true;
}

bool Robot::addLinkRecurse(urdf::LinkConstSharedPtr link, gfx::SceneNode* parent, std::string urdfPath) {
    mLinks.push_back(new Link);
    int linkId = mLinks.size()-1;
    bool success = true;

    if (link->parent_joint) {
        success = attachJoint(link->parent_joint, mLinks[linkId]) && success;
    }

    if (link->visual_array.size() > 0) {
        for (auto& v : link->visual_array) {
            success = attachVisual(v, mLinks[linkId], urdfPath) && success;
        }
    } else if (link->visual) {
        success = attachVisual(link->visual, mLinks[linkId], urdfPath) && success;
    }

    // recurse
    for (auto child : link->child_links) {
        success = addLinkRecurse(child, mLinks[linkId], urdfPath) && success;
    }

    parent->addChild(mLinks[linkId]);

    return success;
}

bool Robot::fromUrdf(std::string filename) {
    urdf::ModelInterfaceSharedPtr model = urdf::parseURDFFile(filename);
    if (!model) return false;

    bool success = true;
    for (auto child : model->getRoot()->child_links) {
        success = addLinkRecurse(child, this, filename) && success;
    }

    if (success) {
        for (auto& [name, joint] : getJoints()) {
            joint->setValue(0);
        }
    }

    return success;
}

}