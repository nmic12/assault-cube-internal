#include "../globals.h"
#include "menu.h"
#include "../Hack/hack.h"

const ImVec2 WindowSize = ImVec2(400, 400);
bool showMenu = false;
HWND gameWindow;
HDC gHDC;
WNDPROC oWndProc = { nullptr };


_SDL_SetRelativeMouseMode originalSetRelativeMouseMode = (_SDL_SetRelativeMouseMode)GetProcAddress(GetModuleHandleA("SDL2.dll"), "SDL_SetRelativeMouseMode");

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK newWNDProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (showMenu)
	{
		if (ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam))
			return 0;
		switch (uMsg)
		{
		case WM_KEYDOWN:
		case WM_KEYUP:
		case WM_CHAR:
		case WM_MOUSEMOVE:
		case WM_LBUTTONDOWN:
		case WM_LBUTTONUP:
		case WM_RBUTTONDOWN:
		case WM_RBUTTONUP:
		case WM_LBUTTONDBLCLK:
		case WM_ACTIVATE:
			return 0;
		}
	}
	return CallWindowProc(oWndProc, hWnd, uMsg, wParam, lParam);
}

Menu::Menu()
{
	hack = new Hack();
}

Menu::~Menu()
{
	unInject();
}

void Menu::ToggleMenu()
{
	showMenu = !showMenu;
	ImGuiIO& io = ImGui::GetIO();
	io.WantCaptureMouse = showMenu;
	io.WantCaptureKeyboard = showMenu;
	io.MouseDrawCursor = showMenu;
	originalSetRelativeMouseMode(showMenu ? 0 : 1);
}

void Menu::Init()
{
	ImGui::CreateContext();
	gameWindow = FindWindow(NULL, "AssaultCube");
	oWndProc = (WNDPROC)SetWindowLongPtr(gameWindow, GWLP_WNDPROC, (LONG_PTR)newWNDProc);
	ImGui_ImplWin32_Init(gameWindow);
	ImGui_ImplOpenGL2_Init();
	ImGui::StyleColorsDark();
	ImGuiIO& io = ImGui::GetIO();

	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableSetMousePos;

	ImGui::SetCurrentContext(ImGui::GetCurrentContext());

	ImGui::SetNextWindowSize(WindowSize);
	init = true;
}

void Menu::SetupContext(HDC hdc)
{
	myContext = wglCreateContext(hdc);
	wglMakeCurrent(hdc, myContext);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	GLint viewport[4];

	glOrtho(0, viewport[2], viewport[3], 0, -1, 1);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glClearColor(0.f,0.f,0.f,1.f);
	contextCreated = true;
}

void Menu::StartRender()
{
	ImGui_ImplOpenGL2_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
}

void Menu::Render()
{

	if (showMenu && originalSetRelativeMouseMode) {
		originalSetRelativeMouseMode(0);
	}
	if (!showMenu)
		return;
	ImGui::SetNextWindowSize(WindowSize);
	ImGui::Begin("Menu", &showMenu);
	if (ImGui::BeginTabBar("da"))
	{
		if (ImGui::BeginTabItem("ESP"))
		{
			ImGui::Checkbox("Esp", &ac::bEsp);
			if (ac::bEsp) {
				ImGui::ColorEdit4("Esp Color", (float*)&ac::espColor);
				ImGui::Checkbox("Team Esp", &ac::teamEsp);
			}
			ImGui::Checkbox("Aimbot", &ac::bAimbot);
			ImGui::SliderFloat("Aimbot Fov", &ac::fAimbotFov, 10.f, 180.f);
			ImGui::EndTabItem();
		}
		ImGui::EndTabBar();
	}
	ImGui::End();
}

void Menu::EndRender()
{
	ImGui::Render();
	ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
}

void Menu::doCheats()
{
	hack->Run();
}

void Menu::unInject()
{
	// 1. Restaura WndProc original
	if (oWndProc)
		SetWindowLongPtr(gameWindow, GWLP_WNDPROC, (LONG_PTR)oWndProc);

	// 2. Limpa ImGui
	if (init) {
		ImGui_ImplOpenGL2_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
	}

	// 3. Deleta contexto OpenGL
	if (myContext) {
		wglMakeCurrent(nullptr, nullptr);
		wglDeleteContext(myContext);
		myContext = nullptr;
	}

	// 4. Deleta o objeto Hack (isso vai chamar ~Hack() que deleta esp)
	if (hack) {
		delete hack;
		hack = nullptr;
	}
}