    /*
    * Workshop 1
    * Computer Graphics course
    * Dept of Computing Science, Umea University
    * Niclas Borlin, niclas.borlin@cs.umu.se
    *
    * Adapted from code by Stefan Johansson, stefanj@cs.umu.se
    */
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
    #include <iostream>
    #include "openglwindow.h"
    #include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

    // Initialize OpenGL context and viewport.
    OpenGLWindow::OpenGLWindow(const GlfwContext &x, std::string title, int width,
        int height, bool verbose)
    {
        
        if (width <= 0 || height <= 0)
            throw std::invalid_argument("Window size must be positive");
        
        // Store verbosity for shutdown
        m_verbose = verbose;

        // Store the title for debugging purposes
        m_title = title;

        if (m_verbose)
        std::cout << "Creating a window with title \"" << m_title << "\"...";
        
        // Store window size and create window
        m_windowWidth = width;
        m_windowHeight = height;

        // Create a window with the requested size and title, in windowed
        // (non-fullscree) mode, without any sharing of resources
        m_window = glfwCreateWindow(width, height, m_title.c_str(), nullptr,
        nullptr);
        //Im adding two ines here
        glfwSetWindowUserPointer(m_window, this); // this shold conneect the glfw window to my c++ object
        glfwSetKeyCallback(m_window, keyCallback); // this should set the key callback for the window
        if (m_window == nullptr) {
        std::cerr << "GLFW: Failed to create a window." << std::endl;
        return;
        }
        // Store a pointer to the OpenGLWindow object in the glfwWindow
        glfwSetWindowUserPointer(m_window, this);
        glfwSetCursorPosCallback(m_window, mouseCallback);
        if (m_verbose)
        std::cout << "done." << std::endl;

        // Have OpenGL calls affect this window's framebuffer
        glfwMakeContextCurrent(m_window);

        // Set redraw speed to one refresh cycle (VSync)
        glfwSwapInterval(1); 

        // Init glad unless it has been loaded before
        static bool gladLoaded = false;
       
        if (!gladLoaded) {
        if (m_verbose)
            std::cout << "Window \"" << m_title << "\": Setting up glad...";
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cerr << "Failed to init glad, exiting." << std::endl;
            return;
        }
        if (m_verbose)
            std::cout << "done." << std::endl;
        // Remember that glad has been loaded
        gladLoaded = true;
        } else {
        // Just do a printout if glad is already loaded
        if (m_verbose)
            std::cout << "Window \"" << m_title
            << "\": glad is already loaded, continuing." << std::endl;
        }

      
        glfwSetWindowUserPointer(m_window, this);
    glfwSetFramebufferSizeCallback(m_window, framebufferSizeCallback);
    IMGUI_CHECKVERSION();

ImGui::CreateContext();

ImGuiIO& io = ImGui::GetIO();

//io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

ImGui::StyleColorsDark();

ImGui_ImplGlfw_InitForOpenGL(m_window, true);

ImGui_ImplOpenGL3_Init(nullptr);
    
    }
    void OpenGLWindow::framebufferSizeCallback(GLFWwindow* w, int width, int height)
    {

    // Recover our object from the raw GLFW pointer
    auto* self = static_cast<OpenGLWindow*>(glfwGetWindowUserPointer(w));
    if (!self)
    return;
    // Must make the context current before the call to glViewPort
    self->makeCurrent();
    glViewport(0, 0, width, height);
    // Store the window size
    self->m_windowWidth = width;
    self->m_windowHeight = height;

     // Redraw immediately unless the window is minimized (size 0)
    if (width > 0 && height > 0) {
    self->displayNow();}
    }
   
    
    void OpenGLWindow::mouseCallback(
    GLFWwindow* window,
    double xpos,
    double ypos)
{
    auto* self = static_cast<OpenGLWindow*>(
        glfwGetWindowUserPointer(window)
    );

    if (!self)
        return;

    if (self->m_firstMouse) {
        self->m_lastX = xpos;
        self->m_lastY = ypos;
        self->m_firstMouse = false;
        if (ImGui::GetIO().WantCaptureMouse)
    return;
        return;
    }

    double dx = xpos - self->m_lastX;
    double dy = ypos - self->m_lastY;

    self->m_lastX = xpos;
    self->m_lastY = ypos;

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT)
        == GLFW_PRESS) {

        self->onMouseMove(dx, dy);
    }
}

    // Close the window if opened and shut down GLFW
    OpenGLWindow::~OpenGLWindow()
    {
        if (ImGui::GetCurrentContext() != nullptr) {
    makeCurrent();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}
        if (m_verbose)
        std::cout << "Window \"" << m_title << "\": Closing GLFW window...";
        if (m_window) {
        glfwDestroyWindow(m_window);
        if (m_verbose)
            std::cout << "done." << std::endl;
        } else {
        if (m_verbose)
            std::cout << "window ptr was null, nothing to do." << std::endl;
        }
    }

    // Set the background color of the window with a specified alpha
    void OpenGLWindow::setBackgroundColor(Vec4 c)
    {
        if (m_verbose)
        std::cout << "Window \"" << m_title << "\": Setting background color to "
            << c.toString(2) << "...";
        // Set the background color
        glClearColor(c.values[0], c.values[1], c.values[2], c.values[3]);
        if (m_verbose)
        std::cout << "done." << std::endl;
    }

    // Set the background color of the window with alpha = 1
    void OpenGLWindow::setBackgroundColor(Vec3 c)
    {
        setBackgroundColor(Vec4(c, 1.0f));
    }

    // Render the content of the window
    void OpenGLWindow::display(void)
    {
        // Clear the framebuffer using the current clear color
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSetKeyCallback(m_window, keyCallback);

        // Present the back buffer to the front buffer
        glfwSwapBuffers(m_window);

        if (m_verbose)
        std::cout << "Window \"" << m_title << "\": display() called." << std::endl;
    }

    // Render the scene 
   void OpenGLWindow::displayNow()
{
    glfwPostEmptyEvent();
}

    // Start the event loop
    void OpenGLWindow::start()
{
    while (!glfwWindowShouldClose(m_window))
    {
        glfwPollEvents();

        makeCurrent();

        // Start a new GUI frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Create the GUI
        DrawGui();

        // Render the 3D object
        display();

        // Render the GUI
        ImGui::Render();

        ImGui_ImplOpenGL3_RenderDrawData(
            ImGui::GetDrawData()
        );

        glfwSwapBuffers(m_window);
    }
}

    void OpenGLWindow::keyCallback(
    GLFWwindow* window,
    int key,
    int scancode,
    int action,
    int mods)
{
    auto* self = static_cast<OpenGLWindow*>(
        glfwGetWindowUserPointer(window)
    );

    if (!self)
        return;

    if (ImGui::GetCurrentContext() &&
        ImGui::GetIO().WantCaptureKeyboard)
        return;

    if (action == GLFW_PRESS ||
        action == GLFW_REPEAT)
    {
        if (ImGui::GetIO().WantCaptureKeyboard)
    return;
        self->onKey(key);
    }
}
