#include "Camera.hpp"
#include <iostream>

namespace gps {

    //Camera constructor
    Camera::Camera(glm::vec3 cameraPosition, glm::vec3 cameraTarget, glm::vec3 cameraUp) {
        //TODO
        this->cameraPosition = cameraPosition;
        this->cameraTarget = cameraTarget;
        this->cameraUpDirection = cameraUp;
        
    }

    //return the view matrix, using the glm::lookAt() function
    glm::mat4 Camera::getViewMatrix() {
        //TODO

        return glm::lookAt(cameraPosition, cameraTarget, this->cameraUpDirection);
    }

    //update the camera internal parameters following a camera move event
    void Camera::move(MOVE_DIRECTION direction, float speed) {
        //TODO
        glm::vec3 cameraFrontDirection = glm::normalize(cameraTarget - cameraPosition);
        glm::vec3 cameraRightDirection = glm::normalize(glm::cross(cameraFrontDirection, cameraUpDirection));
    
        glm::vec3 oldPos = cameraPosition;

        switch (direction)
        {
        case MOVE_FORWARD:
            cameraPosition += cameraFrontDirection * speed;
            cameraTarget += cameraFrontDirection * speed;
            break;

        case MOVE_BACKWARD:
            cameraPosition -= cameraFrontDirection * speed;
            cameraTarget -= cameraFrontDirection * speed;
            break;

        case MOVE_LEFT:
            cameraPosition -= cameraRightDirection * speed;
            cameraTarget -= cameraRightDirection * speed;
            break;

        case MOVE_RIGHT:
            cameraPosition += cameraRightDirection * speed;
            cameraTarget += cameraRightDirection * speed;
            break;

        }
        // limitari
        cameraPosition.x = glm::clamp(cameraPosition.x, -3850.0f, 1700.0f);
        cameraPosition.y = glm::clamp(cameraPosition.y, 1.6f, 100.0f);
        cameraPosition.z = glm::clamp(cameraPosition.z, -2200.0f, 6.0f);

        if (isBlocked(cameraPosition.x, cameraPosition.z))
        {
            cameraPosition = oldPos;
            cameraTarget = cameraPosition + cameraFrontDirection;
        }
        // debug
        std::cout << "Camera pos: "
            << cameraPosition.x << " "
            << cameraPosition.y << " "
            << cameraPosition.z << std::endl;
    }

    //update the camera internal parameters following a camera rotate event
    //yaw - camera rotation around the y axis
    //pitch - camera rotation around the x axis
    void Camera::rotate(float pitch, float yaw) {
        //TODO
        float pitchRad = glm::radians(pitch);
        float yawRad = glm::radians(yaw);

        glm::vec3 direction;
        direction.x = cos(pitchRad) * sin(yawRad);
        direction.y = sin(pitchRad);
        direction.z = cos(pitchRad) * cos(yawRad);

        direction = glm::normalize(direction);

        cameraTarget = cameraPosition + direction;
    }

    glm::vec3 Camera::getPosition() const {
        return cameraPosition;
    }
    void Camera::setPosition(glm::vec3 pos)
    {
        cameraPosition = pos;
    }

    void Camera::setTarget(glm::vec3 target)
    {
        cameraTarget = target;
    }

}
