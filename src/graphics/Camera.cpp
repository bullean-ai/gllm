#include "Graphics/Camera.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Engine {
    Camera::Camera() 
        : position(0.0f, 0.0f, 10.0f), 
          target(0.0f, 0.0f, 0.0f), 
          up(0.0f, 1.0f, 0.0f),
          fov(45.0f),
          aspectRatio(16.0f / 9.0f),
          nearPlane(0.1f),
          farPlane(100.0f),
          type(CameraType::PERSPECTIVE) {
        UpdateVectors();
    }

    Camera::Camera(const Math::Vector3& position, const Math::Vector3& target, const Math::Vector3& up)
        : position(position), target(target), up(up),
          fov(45.0f),
          aspectRatio(16.0f / 9.0f),
          nearPlane(0.1f),
          farPlane(100.0f),
          type(CameraType::PERSPECTIVE) {
        UpdateVectors();
    }

    void Camera::SetPosition(const Math::Vector3& position) {
        this->position = position;
        UpdateVectors();
    }

    void Camera::SetTarget(const Math::Vector3& target) {
        this->target = target;
        UpdateVectors();
    }

    void Camera::SetUp(const Math::Vector3& up) {
        this->up = up;
        UpdateVectors();
    }

    void Camera::SetFOV(float fov) {
        this->fov = fov;
    }

    void Camera::SetAspectRatio(float aspectRatio) {
        this->aspectRatio = aspectRatio;
    }

    void Camera::SetNearPlane(float nearPlane) {
        this->nearPlane = nearPlane;
    }

    void Camera::SetFarPlane(float farPlane) {
        this->farPlane = farPlane;
    }

    void Camera::SetCameraType(CameraType type) {
        this->type = type;
    }

    Math::Matrix4 Camera::GetViewMatrix() const {
        return Math::Matrix4::LookAt(position, target, up);
    }

    Math::Matrix4 Camera::GetProjectionMatrix() const {
        if (type == CameraType::PERSPECTIVE) {
            return Math::Matrix4::Perspective(fov, aspectRatio, nearPlane, farPlane);
        } else {
            // Calculate orthographic projection based on FOV and aspect ratio
            float top = nearPlane * tan(fov * M_PI / 360.0f);
            float right = top * aspectRatio;
            return Math::Matrix4::Orthographic(-right, right, -top, top, nearPlane, farPlane);
        }
    }

    Math::Matrix4 Camera::GetViewProjectionMatrix() const {
        return GetViewMatrix() * GetProjectionMatrix();
    }

    void Camera::UpdateVectors() {
        // Calculate forward vector
        forward = (target - position).Normalize();
        
        // Calculate right vector
        right = forward.Cross(up).Normalize();
        
        // Recalculate up vector to ensure orthogonality
        up = right.Cross(forward).Normalize();
    }

    void Camera::LookAt(const Math::Vector3& target) {
        this->target = target;
        UpdateVectors();
    }
}