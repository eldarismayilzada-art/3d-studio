/*
 * geometryrender.h
 *
 * Workshop 1
 * Computer Graphics course
 * Dept of Computing Science, Umea University
 * Niclas Borlin, niclas.borlin@cs.umu.se
 *
 * Adapted from code by Stefan Johansson, stefanj@cs.umu.se
 */
#pragma once

#include <vector>
#include <memory>
#include <filesystem>
#include "openglwindow.h"
#include "shaderprogram.h"

class GeometryRender : public OpenGLWindow {
public:
    GeometryRender(const GlfwContext &ctx, std::filesystem::path shaderDir,
	std::string title, int width, int height, bool verbose = false);    
    ~GeometryRender() override;
    void updateGeometry(const std::vector<Vec3>& vertices, const std::vector<unsigned int>& indices);
    void initialize();
    virtual void display() override;

private:
    // Created in initialize(); null until then
    std::unique_ptr<ShaderProgram> m_shader;
    std::filesystem::path m_shaderDir; 
    glm::mat4 m_modelMat = glm::mat4(1.0f);
    glm::mat4 m_viewMatrix = glm::mat4(1.0f);
    glm::mat4 m_projectionMatrix = glm::mat4(1.0f);
    void loadObj(const std::string& filename);
    // OpenGL buffers
    void onMouseMove(double dx, double dy) override;
    // handles to 
    GLuint m_vao = 0;
    GLuint m_vBuffer = 0;
    GLuint m_iBuffer = 0;

    // Geometry data
    std::vector<Vec3> m_vertices;
    std::vector<unsigned int> m_indices;
    int m_projectionType = 0;

float m_fov = 60.0f;
float m_nearPlane = 0.1f;
float m_farPlane = 500.0f;

float m_top = 1.0f;
float m_obliqueScale = 0.0f;
float m_obliqueAngleRad = glm::radians(45.0f);

void updateProjection();
void translateCamera(float x, float y, float z);
    void loadGeometry(void);
void DrawGui() override;
std::string m_objFileName;
std::string m_objError;
protected:
    // Allows subclasses to provide their own implementation
    virtual void onKey(int key);
    glm::vec3 m_cameraPos{0.0f, 0.0f, 2.0f};
glm::vec3 m_cameraTarget{0.0f, 0.0f, 0.0f};
glm::vec3 m_cameraUp{0.0f, 1.0f, 0.0f};
};
