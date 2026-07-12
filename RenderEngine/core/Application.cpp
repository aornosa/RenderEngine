#include "core/Application.h"

#define GLFW_INCLUDE_NONE //vulkan later
#include "GLFW/glfw3.h"

#include <stdexcept>
#include <iostream>

namespace engine {
	Application::Application(int t_width, int t_height, const char* t_title, bool t_setFullscreen) :
		m_width(t_width),
		m_height(t_height),
		m_title(t_title),
		m_setFullscreen(t_setFullscreen)
	{
		InitWindow();
	}
	Application::~Application()
	{
		Shutdown();
	}

	void Application::InitWindow() {
		if (!glfwInit()) {
			throw std::runtime_error("Failed to start GLFW");
		}

		// Hook to vulkan later 
		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
		glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

		m_screen = m_setFullscreen ? glfwGetPrimaryMonitor() : nullptr;
		m_window = glfwCreateWindow(m_width, m_height, m_title, m_screen, nullptr);

		if (!m_window)
		{
			glfwTerminate();
			throw std::runtime_error("Failed to create GLFW window");
		}

		glfwSetWindowUserPointer(m_window, this);


	}

	void Application::Run()
	{
		MainLoop();
	}

	void Application::MainLoop()
	{
		double lastTime = glfwGetTime();

		while (!glfwWindowShouldClose(m_window))
		{
			double currentTime = glfwGetTime();
			float deltaTime = static_cast<float>(currentTime - lastTime);
			lastTime = currentTime;

			glfwPollEvents();

			Update(deltaTime);

			// Later: RenderSystem::Update(...) will submit a frame here.
		}
	}

	void Application::Update(float deltaTime) {

	}

	void Application::Shutdown() {
		if (m_window) {
			glfwDestroyWindow(m_window);
			m_window = nullptr;
		}
		glfwTerminate();
	}
}
