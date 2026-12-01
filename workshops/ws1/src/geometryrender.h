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
    // handles to 
    GLuint m_vao = 0;
    GLuint m_vBuffer = 0;
    GLuint m_iBuffer = 0;

    // Geometry data
    std::vector<Vec3> m_vertices;
    std::vector<unsigned int> m_indices;

    void loadGeometry(void);

protected:
    // Allows subclasses to provide their own implementation
    virtual void onKey(int key);
};
