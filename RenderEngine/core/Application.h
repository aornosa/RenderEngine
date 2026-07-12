#pragma once

struct GLFWwindow;
struct GLFWmonitor;

namespace engine {
	class Application {
	public :
		Application(int t_width, int t_height, const char* t_title, bool t_setFullscreen);
		~Application();

		//One instance only
		Application(const Application&) = delete;
		Application& operator=(const Application&) = delete;

		void Run();
		
	private:
		void InitWindow();
		void MainLoop();
		void Shutdown();

		void Update(float deltaTime);

		int				m_width,
						m_height;
		const char*		m_title;
		GLFWwindow*		m_window = nullptr;
		bool			m_setFullscreen;

		GLFWmonitor*	m_screen;
	};
}
