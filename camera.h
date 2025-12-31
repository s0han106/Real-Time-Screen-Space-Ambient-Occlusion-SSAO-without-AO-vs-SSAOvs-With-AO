#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

enum class Camera_movement{
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
};

const GLfloat PITCH = 0.0f;
const GLfloat YAW = -90.0f;
const GLfloat Speed = 6.0f;
const GLfloat SENSITIVITY = 0.25f;
const GLfloat ZOOM = 60.0f;

class camera {
public:
    camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), GLfloat yaw = YAW, GLfloat pitch = PITCH)
        : front(glm::vec3(0.0f, 0.0f, -1.0f)), speed(Speed), sensitivity(SENSITIVITY), zoom(ZOOM) {
        this->position = position;
        this->worldUp = up;
        this->yaw = yaw;
        this->pitch = pitch;
        updateCameraVector();
    }

    void ProcessScroll(GLfloat yOffset) {
        zoom -= yOffset;
        if (zoom < 1.0f) zoom = 1.0f;
        if (zoom > 90.0f) zoom = 90.0f;
    }

    camera(GLfloat posX, GLfloat posY, GLfloat posZ, GLfloat upX, GLfloat upY, GLfloat upZ, GLfloat yaw = YAW, GLfloat pitch = PITCH)
        : front(glm::vec3(0.0f, 0.0f, -1.0f)) {
        this->position = glm::vec3(posX, posY, posZ);
        this->worldUp = glm::vec3(upX, upY, upZ);
        this->yaw = yaw;
        this->pitch = pitch;
        updateCameraVector();
    }

    glm::mat4 GetViewMatrix() {
        return glm::lookAt(this->position, this->position + this->front, this->up);
    }

    GLfloat GetZoom() {
        return zoom;
    }

    void ProcessKeyboard(Camera_movement direction, GLfloat deltaTime) {
        GLfloat velocity = speed * deltaTime;
        if (direction == Camera_movement::FORWARD) {
            this->position += this->front * velocity;
        }
        if (direction == Camera_movement::BACKWARD) {
            this->position -= this->front * velocity;
        }
        if (direction == Camera_movement::LEFT) {
            this->position -= this->right * velocity;
        }
        if (direction == Camera_movement::RIGHT) {
            this->position += this->right * velocity;
        }
    }

    void ProcessMouse(GLfloat xOffset, GLfloat yOffset) {
        xOffset *= SENSITIVITY;
        yOffset *= SENSITIVITY;

        this->yaw += xOffset;
        this->pitch += yOffset;

        if (this->pitch > 89.0f) this->pitch = 89.0f;
        if (this->pitch < -89.0f) this->pitch = -89.0f;

        updateCameraVector();
    }

private:
    GLfloat yaw, pitch, zoom;
    GLfloat speed, sensitivity;
    glm::vec3 position, front, up, right, worldUp;

    void updateCameraVector() {
        glm::vec3 front;
        front.x = cos(glm::radians(this->pitch)) * cos(glm::radians(this->yaw));
        front.y = sin(glm::radians(this->pitch));
        front.z = cos(glm::radians(this->pitch)) * sin(glm::radians(this->yaw));
        this->front = glm::normalize(front);
        this->right = glm::normalize(glm::cross(this->front, this->worldUp));
        this->up = glm::normalize(glm::cross(this->right, this->front));
    }
};
