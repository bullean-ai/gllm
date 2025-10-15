#pragma once

#include "Math/Vector3.h"
#include "Math/Matrix4.h"

namespace Engine {
    enum class CameraType {
        PERSPECTIVE,
        ORTHOGRAPHIC
    };

    class Camera {
    public:
        Camera();
        Camera(const Math::Vector3& position, const Math::Vector3& target, const Math::Vector3& up);
        
        void SetPosition(const Math::Vector3& position);
        void SetTarget(const Math::Vector3& target);
        void SetUp(const Math::Vector3& up);
        void SetFOV(float fov);
        void SetAspectRatio(float aspectRatio);
        void SetNearPlane(float nearPlane);
        void SetFarPlane(float farPlane);
        void SetCameraType(CameraType type);

        const Math::Vector3& GetPosition() const { return position; }
        const Math::Vector3& GetTarget() const { return target; }
        const Math::Vector3& GetUp() const { return up; }
        const Math::Vector3& GetForward() const { return forward; }
        const Math::Vector3& GetRight() const { return right; }
        
        float GetFOV() const { return fov; }
        float GetAspectRatio() const { return aspectRatio; }
        float GetNearPlane() const { return nearPlane; }
        float GetFarPlane() const { return farPlane; }
        CameraType GetCameraType() const { return type; }

        Math::Matrix4 GetViewMatrix() const;
        Math::Matrix4 GetProjectionMatrix() const;
        Math::Matrix4 GetViewProjectionMatrix() const;

        void UpdateVectors();
        void LookAt(const Math::Vector3& target);

    private:
        Math::Vector3 position;
        Math::Vector3 target;
        Math::Vector3 up;
        Math::Vector3 forward;
        Math::Vector3 right;
        
        float fov;
        float aspectRatio;
        float nearPlane;
        float farPlane;
        CameraType type;
    };
}