#pragma once

#include "ALVR-common/packet_types.h"
#include "TrackedDevice.h"
#include "openvr_driver_wrap.h"
#include <map>

class Controller : public TrackedDevice {
public:
    Controller(uint64_t deviceID, vr::EVRSkeletalTrackingLevel skeletonLevel);
    virtual ~Controller() {};
    void RegisterButton(uint64_t id);
    void SetButton(uint64_t id, FfiButtonValue value);
    bool OnPoseUpdate(uint64_t targetTimestampNs, float predictionS, FfiHandData handData);

private:
    static const int SKELETON_BONE_COUNT = 31;
    static const int ANIMATION_FRAME_COUNT = 15;

    std::map<uint64_t, vr::VRInputComponentHandle_t> m_buttonHandles;

    vr::VRInputComponentHandle_t m_compHaptic;
    vr::VRInputComponentHandle_t m_compSkeleton = vr::k_ulInvalidInputComponentHandle;
    vr::EVRSkeletalTrackingLevel m_skeletonLevel;

    uint64_t m_poseTargetTimestampNs;

    // Maintain-pose-on-tracking-loss support (see Settings::m_maintainControllerPoseOnTrackingLoss
    // and Settings::m_maintainHandPoseOnTrackingLoss).
    enum DriveKind { DriveKind_None, DriveKind_Controller, DriveKind_Hand };
    // What drove this device the last time it was live: controller data or camera hand data.
    DriveKind m_lastDriveKind = DriveKind_None;
    // 0 = live, 1 = holding because the position is invalid, 2 = holding because input was lost.
    int m_holdState = 0;
    // True while the last submitted pose was a re-submission of an older one.
    bool m_poseHeld = false;
    DriveKind m_loggedDataKind = DriveKind_None;
    uint64_t m_lastDataKindLogNs = 0;
    void LogDataKind(DriveKind kind, bool valid, uint64_t nowNs);
    bool ShouldMaintain(DriveKind kind) const;
    bool CanHoldPose() const;
    void HoldPose(float predictionS);
    void SubmitUntrackedPose(float predictionS);
    void SetHoldState(int newState);

    // These variables are used for controller hand animation
    // todo: move to rust
    float m_thumbTouchAnimationProgress = 0;
    float m_indexTouchAnimationProgress = 0;
    bool m_currentThumbTouch = false;
    bool m_lastThumbTouch = false;
    bool m_currentTriggerTouch = false;
    bool m_lastTriggerTouch = false;
    float m_triggerValue = 0;
    float m_gripValue = 0;

    vr::VRInputComponentHandle_t getHapticComponent();
    void GetBoneTransform(bool withController, vr::VRBoneTransform_t outBoneTransform[]);

    // TrackedDevice
    bool activate() final;
    void* get_component([[maybe_unused]] const char* component_name_and_version) final {
        return nullptr;
    }
};
