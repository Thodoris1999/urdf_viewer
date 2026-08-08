#pragma once

#include "gfx/SceneNode.hpp"
#include "gfx/Drawable.hpp"

#include "urdf_model/link.h"

#include <string>
#include <unordered_map>

namespace ocrb {

class Joint {
public:
    Joint() : mDirty(false) {}
    virtual ~Joint() {}
    /// @beginSetters
    void setValue(float val) { mValue = val; mDirty = true; }
    /// @endSetters

    /// @beginGetters
    float getValue() const { return mValue; }
    /// @endGetters

    virtual bolt::math::Matrix44f getMatrix() const = 0;

protected:
    float mValue;
    friend class Link;
    bool mDirty;
};

class RevoluteJoint : public  Joint {
public:
    RevoluteJoint(bolt::math::Matrix44f origin, bolt::math::Vector3f axis);
    virtual bolt::math::Matrix44f getMatrix() const override;

private:
    bolt::math::Matrix44f mOrigin;
    bolt::math::Vector3f mAxis;
};

class PrismaticJoint : public  Joint {
public:
    PrismaticJoint(bolt::math::Matrix44f origin, bolt::math::Vector3f axis);
    virtual bolt::math::Matrix44f getMatrix() const override;

private:
    bolt::math::Matrix44f mOrigin;
    bolt::math::Vector3f mAxis;
};

class FixedJoint : public  Joint {
public:
    FixedJoint(bolt::math::Matrix44f origin);
    virtual bolt::math::Matrix44f getMatrix() const override;

private:
    bolt::math::Matrix44f mOrigin;
};

class Link : public bolt::gfx::SceneNode {
public:
    /// @beginSetters
    void setJoint(Joint* joint) {mJoint = joint; }
    /// @endSetters

    /// @beginGetters
    const Joint* getJoint() const { return mJoint; }
    Joint* getJoint() { return mJoint; }
    /// @endGetters

    virtual void updateWorldTransforms(bool parentDirty = false) override;

private:
    /// joint that connects link to parent link. Can be null if link is considered root
    Joint* mJoint;
};

class Robot : public bolt::gfx::SceneNode {
public:
    virtual ~Robot();
    bool fromUrdf(std::string filename);
    
    void setJointValue(const std::string& name, float value);
    float getJointValue(const std::string& name) const;

    const std::unordered_map<std::string, Joint*>& getJoints() const { return mJoints; }

private:
    bool attachJoint(urdf::JointSharedPtr joint, Link* link);
    bool attachVisual(urdf::VisualSharedPtr v, bolt::gfx::SceneNode* parent, std::string urdfPath);
    bool addLinkRecurse(urdf::LinkConstSharedPtr link, bolt::gfx::SceneNode* parent, std::string urdfPath);

    std::vector<Link*> mLinks;
    std::unordered_map<std::string, Joint*> mJoints;
    std::vector<bolt::gfx::SceneNode*> mVisuals;
};

} // ocrb
