// PathTracer.cpp : définit le point d'entrée de l'application.
//

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#define NOMINMAX

#include <cstdlib> // EXIT_SUCCESS, EXIT_FAILURE
#include <cassert>
#include <chrono>
#include <fstream>
#include <array>
#define NOMINMAX
#include <windows.h>
#include <wrl.h>
#include <shellapi.h>

#include <assimp/Importer.hpp>      // C++ importer interface
#include <assimp/scene.h>           // Output data structure
#include <assimp/postprocess.h>     // Post processing flags

#include <OpenImageIO/imageio.h>

#include "PathTracer.h"

#include <scene/SceneNode.h>
#include <scene/SceneLoader.h>

#include "math/vector.h"
#include "math/bounds.h"
#include "film/Film.h"
#include "render/Renderer.h"
#include "color/Spectrum.h"

using namespace PT;

#if defined(CreateWindow)
#undef CreateWindow
#endif

using namespace Microsoft::WRL;

using namespace OIIO;


// Use WARP adapter
bool g_UseWarp = false;

uint32_t g_ClientWidth = 500;

uint32_t g_ClientHeight = 400;

// Set to true once the DX12 objects have been initialized.
bool g_IsInitialized = false;

// Window handle.
HWND g_hWnd;

// Previous window rectangle (used to toggle fullscreen state, to go back to windowed).
RECT g_WindowRect;

static Film* film = nullptr;
static std::shared_ptr<Scene> scene = nullptr;
static HANDLE hBitmap = 0;
/**
 * \brief Current render region (should be smaller or equal to film buffer), in pixel coordinates.
 */
static Bounds2<size_t> renderRegion{ Vector2<size_t>{0}, Vector2<size_t>{1} };
/**
 * \brief The rect that the user is creating by dragging the mouse while pressing the left mouse button.
 */
static RECT draggedRectRenderRegion;
/**
 * \brief Whether or not the user is creating a render region by dragging the mouse while pressing the left mouse button.
 */
static bool isDraggingRectRenderRegion{false};
/**
 * \brief Whether or not to render the scene to a region of th film buffer, specified in renderRegion.
 */
static bool useRegion{ false };

static AOV currentAOV = AOV::BEAUTY;

#define PARALLEL 1
#if PARALLEL
Renderer renderer;
#else
Renderer renderer{1};
#endif


// By default, use windowed mode.
// Can be toggled with the Alt+Enter or F11
bool g_Fullscreen = false;

// Window callback function (forward declaration).
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);


void RegisterWindowClass(HINSTANCE hInst, const wchar_t* windowClassName)
{
    // Register a window class for creating our render window with.
    WNDCLASSEXW windowClass = {};

    windowClass.cbSize = sizeof(WNDCLASSEX);
    windowClass.style = CS_HREDRAW | CS_VREDRAW;
    windowClass.lpfnWndProc = &WndProc;
    windowClass.cbClsExtra = 0;
    windowClass.cbWndExtra = 0;
    windowClass.hInstance = hInst;
    windowClass.hIcon = ::LoadIcon(hInst, 0);
    windowClass.hCursor = ::LoadCursor(NULL, IDC_ARROW);
    windowClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    windowClass.lpszMenuName = NULL;
    windowClass.lpszClassName = windowClassName;
    windowClass.hIconSm = ::LoadIcon(hInst, NULL);

    static ATOM atom = ::RegisterClassExW(&windowClass);
    assert(atom > 0);
}

HWND CreateWindow(const wchar_t* windowClassName, HINSTANCE hInst,
    const wchar_t* windowTitle, uint32_t width, uint32_t height)
{
    int screenWidth = ::GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = ::GetSystemMetrics(SM_CYSCREEN);

    RECT windowRect = { 0, 0, static_cast<LONG>(width), static_cast<LONG>(height) };
    ::AdjustWindowRect(&windowRect, WS_OVERLAPPEDWINDOW, FALSE);

    int windowWidth = windowRect.right - windowRect.left;
    int windowHeight = windowRect.bottom - windowRect.top;

    // Center the window within the screen. Clamp to 0, 0 for the top-left corner.
    int windowX = std::max<int>(0, (screenWidth - windowWidth) / 2);
    int windowY = std::max<int>(0, (screenHeight - windowHeight) / 2);

    HWND hWnd = ::CreateWindowExW(
        NULL,
        windowClassName,
        windowTitle,
        WS_OVERLAPPEDWINDOW,
        windowX,
        windowY,
        windowWidth,
        windowHeight,
        NULL,
        NULL,
        hInst,
        nullptr
    );

    assert(hWnd && "Failed to create window");

    return hWnd;
}
/*
static std::atomic_bool needs_re_render{true};

void ReRender()
{
    needs_re_render = true;
    needs_re_render.notify_one();
}

static void StartRenderThread()
{
    std::cout << "Starting new render thread." << std::endl;
    render_thread = new std::thread([&]()
		{
            std::mutex mutex;
            std::condition_variable cv;
            while (true)
            {
                std::cout << "Waiting for needs_re_render." << std::endl;
                // std::unique_lock lock(mutex);
                needs_re_render.wait(true);
                {
                    std::cout << "Re-render." << std::endl;
                	// Apply camera changes
                    Camera& camera = scene->GetCamera(scene->GetMainCameraIndex());
                    if (camera.IsDirty())
                    {
						scene->GetCamera(scene->GetMainCameraIndex()).UpdateProjectionMatrix();
                    }

                    std::chrono::high_resolution_clock clock;
                    auto t0 = clock.now();

                    film->Clear();
                    scene->Render(scene->GetMainCameraIndex(), film);
                    auto t1 = clock.now();
                    auto delta_time = t1 - t0;
                    double elapsed_seconds = delta_time.count() * 1e-9;
                    std::cout << "Render finished (thread id : " << std::this_thread::get_id() << ") : " << elapsed_seconds << "s." << std::endl;
                    needs_re_render = false;
                }
            }
        });
    // TODO : handle join or detach
    render_thread->detach();
    ReRender();
}*/


void Update()
{
    static uint64_t frameCounter = 0;
    static double elapsedSeconds = 0.0;
    static std::chrono::high_resolution_clock clock;
    static auto t0 = clock.now();

    frameCounter++;
    auto t1 = clock.now();
    auto deltaTime = t1 - t0;
    t0 = t1;

    elapsedSeconds += deltaTime.count() * 1e-9;
    if (elapsedSeconds > 1.0)
    {
        char buffer[500];
        auto fps = frameCounter / elapsedSeconds;
        sprintf_s(buffer, 500, "FPS: %f\n", fps);
        OutputDebugStringA(buffer);
        SetWindowTextA(g_hWnd, buffer);

        frameCounter = 0;
        elapsedSeconds = 0.0;
    }

    // const size_t main_camera_index = scene->GetMainCameraIndex();
    // scene->Render(main_camera_index, film);
    film->Resolve();
    DeleteObject(hBitmap);
    hBitmap = CreateBitmap(g_ClientWidth, g_ClientHeight, 1, 32, static_cast<void*>(film->GetBgrBuffer()));
}

static void UpdateCamerasRatio()
{
    Real aspect_ratio = g_ClientWidth / static_cast<Real>(g_ClientHeight);
    for (size_t i = 0; i < scene->GetNumCameras(); i++)
    {
        Camera& camera = scene->GetCamera(i);
        camera.SetAspectRatio(aspect_ratio);
        camera.UpdateProjectionMatrix();
    }
}

static void ClearAndRender()
{
    renderer.CancelRender();
    renderer.WaitAndClearFilm(film);
    Camera& scene_main_camera = scene->GetCamera(scene->GetMainCameraIndex());
    if (scene_main_camera.IsDirty())
    {
        scene_main_camera.UpdateProjectionMatrix();
    }
    renderer.RenderScene(scene.get(), scene_main_camera, film, useRegion ? std::optional<Bounds2<size_t>>{renderRegion} : std::nullopt, currentAOV);
}

void Resize(uint32_t width, uint32_t height)
{
    if (g_ClientWidth != width || g_ClientHeight != height)
    {
        // Don't allow 0 size swap chain back buffers.
        g_ClientWidth = std::max(1u, width);
        g_ClientHeight = std::max(1u, height);

        renderer.CancelRender();
        renderer.WaitAndClearFilm(film);
        film->Resize(g_ClientWidth, g_ClientHeight);
        UpdateCamerasRatio();
    	hBitmap = CreateBitmap(g_ClientWidth, g_ClientHeight, 1, 32, static_cast<void*>(film->GetBgrBuffer()));
        if (useRegion)
        {
            std::optional<Bounds2<size_t>> corrected_bounds = film->GetBounds().Intersection(renderRegion);
            if (corrected_bounds.has_value())
            {
                renderRegion = corrected_bounds.value();
                draggedRectRenderRegion.right = static_cast<LONG>(renderRegion.GetTopRightCorner().GetX());
                draggedRectRenderRegion.left = static_cast<LONG>(renderRegion.GetOrigin().GetX());
                draggedRectRenderRegion.top = static_cast<LONG>(film->GetHeight() - renderRegion.GetOrigin().GetY() - 1);
                draggedRectRenderRegion.bottom = static_cast<LONG>(film->GetHeight() - renderRegion.GetTopRightCorner().GetY() - 1);
            }
            else
            {
                useRegion = false;
            }
        }
    	ClearAndRender();
    }
}

void SetFullscreen(bool fullscreen)
{
    if (g_Fullscreen != fullscreen)
    {
        g_Fullscreen = fullscreen;

        if (g_Fullscreen) // Switching to fullscreen.
        {
            // Store the current window dimensions so they can be restored 
            // when switching out of fullscreen state.
            ::GetWindowRect(g_hWnd, &g_WindowRect);

            // Set the window style to a borderless window so the client area fills
            // the entire screen.
            UINT windowStyle = WS_OVERLAPPEDWINDOW & ~(WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX);

            ::SetWindowLongW(g_hWnd, GWL_STYLE, windowStyle);

            // Query the name of the nearest display device for the window.
            // This is required to set the fullscreen dimensions of the window
            // when using a multi-monitor setup.
            HMONITOR hMonitor = ::MonitorFromWindow(g_hWnd, MONITOR_DEFAULTTONEAREST);
            MONITORINFOEX monitorInfo = {};
            monitorInfo.cbSize = sizeof(MONITORINFOEX);
            ::GetMonitorInfo(hMonitor, &monitorInfo);

            ::SetWindowPos(g_hWnd, HWND_TOP,
                monitorInfo.rcMonitor.left,
                monitorInfo.rcMonitor.top,
                monitorInfo.rcMonitor.right - monitorInfo.rcMonitor.left,
                monitorInfo.rcMonitor.bottom - monitorInfo.rcMonitor.top,
                SWP_FRAMECHANGED | SWP_NOACTIVATE);

            ::ShowWindow(g_hWnd, SW_MAXIMIZE);
        }
        else
        {
            // Restore all the window decorators.
            ::SetWindowLong(g_hWnd, GWL_STYLE, WS_OVERLAPPEDWINDOW);

            ::SetWindowPos(g_hWnd, HWND_NOTOPMOST,
                g_WindowRect.left,
                g_WindowRect.top,
                g_WindowRect.right - g_WindowRect.left,
                g_WindowRect.bottom - g_WindowRect.top,
                SWP_FRAMECHANGED | SWP_NOACTIVATE);

            ::ShowWindow(g_hWnd, SW_NORMAL);
        }
    }
}

static void DebugPrint(LPCTSTR lpszFormat, ...)
{
    TCHAR buffer[1024];
    va_list args;
    va_start(args, lpszFormat);
    int nBuf = _vsnprintf_s(buffer, 512, lpszFormat, args);
    if (nBuf > -1)
        OutputDebugString(buffer);
    else
        OutputDebugString("DebugPrint buffer overflow\n");
    va_end(args);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (g_IsInitialized)
    {
        switch (message)
        {
        case WM_PAINT:
        {
            Update();
            PAINTSTRUCT ps;
            // Prepares the window for painting and fills the values of the PAINTSTRUCT. It returns a handle to the device context or 0 if it failed.
            HDC hdc = GetDC(hwnd); // BeginPaint(hwnd, &ps);
            FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));
            if (hdc == 0)
            {
                OutputDebugString("Could not find the device context for painting.\n");
            }
            else if (hBitmap != 0)
            {
                // Creates a memory device context with the device
                HDC hdcMem = CreateCompatibleDC(hdc);
                // Selects hBitmap into the memory device context, replacing the old object, which is returned.
                HGDIOBJ oldBitmap = SelectObject(hdcMem, hBitmap);
                BITMAP bitmap;
                GetObject(hBitmap, sizeof(bitmap), &bitmap);
                BitBlt(hdc, 0, 0, bitmap.bmWidth, bitmap.bmHeight, hdcMem, 0, 0, SRCCOPY);

                SelectObject(hdcMem, oldBitmap);
                DeleteDC(hdcMem);
                if (useRegion || isDraggingRectRenderRegion)
                {
                    HPEN pen = CreatePen(
                        PS_DASH,
                        0, // One pixel
                        RGB(255, 0, 0)
                    );
                    SelectObject(hdc, GetStockObject(NULL_BRUSH));
                    SelectObject(hdc, pen);
                    Rectangle(hdc, draggedRectRenderRegion.left, draggedRectRenderRegion.top,
                        draggedRectRenderRegion.right, draggedRectRenderRegion.bottom);
                    
                    DeleteObject(pen);
                }
            }
            // EndPaint(hwnd, &ps);
            ReleaseDC(hwnd, hdc);
            // Request re-draw
            InvalidateRect(hwnd, NULL, FALSE);
        }
            break;
        case WM_LBUTTONDOWN:
            if (!isDraggingRectRenderRegion)
            {
                draggedRectRenderRegion.left = LOWORD(lParam);
                draggedRectRenderRegion.bottom = HIWORD(lParam);
                draggedRectRenderRegion.right = LOWORD(lParam);
                draggedRectRenderRegion.top = HIWORD(lParam);
                isDraggingRectRenderRegion = true;
            }
            break;
        case WM_MOUSEMOVE:
            if (isDraggingRectRenderRegion)
            {
                draggedRectRenderRegion.right = LOWORD(lParam);
                draggedRectRenderRegion.top = HIWORD(lParam);
            }
            break;
        case WM_LBUTTONUP:
        {
                if (isDraggingRectRenderRegion)
                {
                    int startX = draggedRectRenderRegion.left;
                    int startY = draggedRectRenderRegion.bottom;
                    int endX = LOWORD(lParam);
                    int endY = HIWORD(lParam);
                    draggedRectRenderRegion.right = endX;
                    draggedRectRenderRegion.top = endY;

                    size_t width = std::abs(endX - startX);
                    size_t height = std::abs(endY - startY);

                    isDraggingRectRenderRegion = false;

                    if (width > 0 && height > 0)
                    {
                        // Flip y start coordinate
                        size_t start_y = static_cast<size_t>(film->GetHeight()) - (std::min(startY, endY) + height - 1);
                        renderRegion = Bounds2<size_t>{ Vector2<size_t>{static_cast<size_t>(std::min(startX, endX)), start_y }, Vector2<size_t>{width, height} };
                        useRegion = true;
                        ClearAndRender();
                    }
                    else
                    {
                        useRegion = false;
                    }
                }
        }
            break;
        case WM_RBUTTONUP:
            useRegion = false;
            ClearAndRender();
            break;
        case WM_SYSKEYDOWN:
        case WM_KEYDOWN:
        {
            bool alt = (::GetAsyncKeyState(VK_MENU) & 0x8000) != 0;

            switch (wParam)
            {
            case VK_ESCAPE:
                ::PostQuitMessage(0);
                break;
            case VK_UP:
            {
                Camera& camera = scene->GetCamera(scene->GetMainCameraIndex());
                camera.SetHorizontalFOV(Clamp(camera.GetHorizontalFOV() * 1.5f, static_cast<Real>(1), static_cast<Real>(180)));
                std::cout << "Horizontal FOV : " << camera.GetHorizontalFOV() << std::endl;
                ClearAndRender();
            }
                break;
            case VK_DOWN:
            {
                Camera& camera2 = scene->GetCamera(scene->GetMainCameraIndex());
                camera2.SetHorizontalFOV(Clamp(camera2.GetHorizontalFOV() / 1.5f, static_cast<Real>(1), static_cast<Real>(180)));
                std::cout << "Horizontal FOV : " << camera2.GetHorizontalFOV() << std::endl;
                ClearAndRender();
            }
                break;
            case VK_RIGHT:
                currentAOV = static_cast<AOV>((static_cast<int>(currentAOV) + 1) % static_cast<int>(AOV::AOV_NUM));
                std::cout << "Current AOV : " << AOV_NAMES[static_cast<size_t>(currentAOV)] << std::endl;
                renderer.CancelRender();
                renderer.WaitAndClearFilm(film);
                film->SetAOV(currentAOV);
                ClearAndRender();
                break;
            case VK_LEFT:
            {
                int aov_index = static_cast<int>(currentAOV) - 1;
                if (aov_index < 0)
                {
                    aov_index = static_cast<int>(AOV::AOV_NUM) - 1;
                }
                currentAOV = static_cast<AOV>(aov_index);
                std::cout << "Current AOV : " << AOV_NAMES[static_cast<size_t>(currentAOV)] << std::endl;
                renderer.CancelRender();
                renderer.WaitAndClearFilm(film);
                film->SetAOV(currentAOV);
                ClearAndRender();
            }
                break;
            case VK_RETURN:
                if (alt)
                {
            case VK_F11:
                SetFullscreen(!g_Fullscreen);
                }
                break;
            }
        }
        break;
        // The default window procedure will play a system notification sound 
        // when pressing the Alt+Enter keyboard combination if this message is 
        // not handled.
        case WM_SYSCHAR:
            break;
        case WM_SIZE:
        {
            RECT clientRect = {};
            ::GetClientRect(g_hWnd, &clientRect);

            int width = clientRect.right - clientRect.left;
            int height = clientRect.bottom - clientRect.top;

            Resize(width, height);
        }
        break;
        case WM_DESTROY:
            ::PostQuitMessage(0);
            break;
        default:
            return ::DefWindowProcW(hwnd, message, wParam, lParam);
        }
    }
    else
    {
        return ::DefWindowProcW(hwnd, message, wParam, lParam);
    }

    return 0;
}

// https://gist.github.com/kingseva/a918ec66079a9475f19642ec31276a21
void BindStdHandlesToConsole()
{
    errno_t error;
    FILE* ignored = 0;
    // Redirect the CRT standard input, output, and error handles to the console
    error = freopen_s(&ignored, "CONIN$", "r", stdin);
    CHECK(error == 0, "Could not reopen stdin.");
    error = freopen_s(&ignored, "CONOUT$", "w", stderr);
    CHECK(error == 0, "Could not reopen stderr.");
    error = freopen_s(&ignored, "CONOUT$", "w", stdout);
    CHECK(error == 0, "Could not reopen stdout.");

    // Note that there is no CONERR$ file
    HANDLE hStdout = CreateFile("CONOUT$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

    CHECK(hStdout != INVALID_HANDLE_VALUE, "CreateFile failed on CONOUT$.");
    
	HANDLE hStdin = CreateFile("CONIN$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);


    CHECK(hStdout != INVALID_HANDLE_VALUE, "CreateFile failed on CONIN$.");

    BOOL success;

    success = SetStdHandle(STD_OUTPUT_HANDLE, hStdout);

    CHECK(success, "SetStdHandle failed on STD_OUTPUT_HANDLE.");

    success = SetStdHandle(STD_ERROR_HANDLE, hStdout);

    CHECK(success, "SetStdHandle failed on STD_ERROR_HANDLE.");

    success = SetStdHandle(STD_INPUT_HANDLE, hStdin);

    CHECK(success, "SetStdHandle failed on STD_INPUT_HANDLE.");

    //Clear the error state for each of the C++ standard stream objects. 
    std::wclog.clear();
    std::clog.clear();
    std::wcout.clear();
    std::cout.clear();
    std::wcerr.clear();
    std::cerr.clear();
    std::wcin.clear();
    std::cin.clear();
}

int WINAPI wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ PWSTR pCmdLine, _In_ int nCmdShow)
{
    AllocConsole();
    BindStdHandlesToConsole();

    RGBSpectrumConversionMethod conversion_method{ RGBSpectrumConversionMethod::SMITS_1999 };
    std::wstring output_file_name{ L"" };
    bool output_to_file{ false };
    bool output_to_window{ true };
    size_t samples_per_pixel{ 32 };

    int num_args{ 0 };
    LPWSTR *args{ 0 };
    if ((args = CommandLineToArgvW(pCmdLine, &num_args)) == 0)
    {
        return EXIT_FAILURE;
    }

    for (int i = 0; i < num_args; i++)
    {
	    if (wcscmp(args[i], L"-rgbToSpectrumMethod") == 0)
	    {
		    if (i >= num_args - 1)
		    {
                OutputDebugString("Missing required parameter after -rgbToSpectrumMethod : [smits1999, scottburns].\n");
                return EXIT_FAILURE;
		    }
            else
            {
                if (wcscmp(args[i + 1], L"smits1999") == 0)
                {
                    conversion_method = RGBSpectrumConversionMethod::SMITS_1999;
                }
                else if (wcscmp(args[i + 1], L"scottburns") == 0)
                {
                    conversion_method = RGBSpectrumConversionMethod::SCOTT_BURNS;
                }
                else
                {
                    OutputDebugString("Unknown parameter for -rgbToSpectrumMethod, valid parameter values are : [smits1999, scottburns].\n");
                }
                i++;
            }
	    }
        else if (wcscmp(args[i], L"-out") == 0)
        {
            if (i >= num_args - 1)
            {
                OutputDebugString("Missing required parameter after -out : file name.\n");
                return EXIT_FAILURE;
            }
            else
            {
                output_file_name = args[i + 1];
                output_to_file = true;
                i++;
            }
        }
        else if (wcscmp(args[i], L"-aov") == 0)
        {
            if (i >= num_args - 1)
            {
                OutputDebugString("Missing required parameter after -aov : aov number.\n");
                return EXIT_FAILURE;
            }
            else
            {
                std::wstring aov_name{ args[i + 1] };

                int aov_value = std::stoi(aov_name);
                if (aov_value >= 0 && aov_value < static_cast<uint32_t>(AOV::AOV_NUM))
                {
                    currentAOV = static_cast<AOV>(aov_value);
                }
                else
                {
                    OutputDebugString("Invalid AOV value.");
                    return EXIT_FAILURE;
                }

                i++;
            }
        }
        else if (wcscmp(args[i], L"-samples") == 0)
        {
            if (i >= num_args - 1)
            {
                OutputDebugString("Missing required parameter after -samples : number of samples.\n");
                return EXIT_FAILURE;
            }
            else
            {
                std::wstring samples_text{ args[i + 1] };

                int samples_value = std::stoi(samples_text);
                if (samples_value > 0)
                {
                    samples_per_pixel = static_cast<size_t>(samples_value);
                }
                else
                {
                    OutputDebugString("Invalid samples value.");
                    return EXIT_FAILURE;
                }

                i++;
            }
        }
        else if (wcscmp(args[i], L"-window") == 0)
        {
            output_to_window = true;
        }
    }


    // hInstance is a handle to the current module
    // hPrevInstance is 0 (legacy parameter)
    // pCmdLine is the command line string
    // nCmdShow is a code that specifies how the program was started (minimized, ...), https://docs.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-showwindow

    // Windows 10 Creators update adds Per Monitor V2 DPI awareness context.
    // Using this awareness context allows the client area of the window 
    // to achieve 100% scaling while still allowing non-client window content to 
    // be rendered in a DPI sensitive fashion.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    // Window class name. Used for registering / creating the window.
    const wchar_t* windowClassName = L"Path Tracer";

    RegisterWindowClass(hInstance, windowClassName);
    g_hWnd = CreateWindow(windowClassName, hInstance, L"Path Tracer Display",
        g_ClientWidth, g_ClientHeight);

    // Initialize the global window rect variable.
    ::GetWindowRect(g_hWnd, &g_WindowRect);

    SceneLoader loader{conversion_method};
    scene = loader.LoadScene(R"(C:\Users\timgo\Desktop\Cours Master\S2\Memoire\PathTracer\data\TestLights.gltf)");
    OutputDebugString("Loaded scene.\n");
    if (scene == nullptr)
    {
        OutputDebugString("The scene could not be loaded.\n");
        return EXIT_FAILURE;
    }
    else
    {
        std::stringstream strstream{};
        strstream << *scene;
        OutputDebugString(strstream.str().c_str());
    }

    film = new Film{ g_ClientWidth , g_ClientHeight, currentAOV, samples_per_pixel, output_to_file ? FilmOutput::BOTH : FilmOutput::WINDOW };
    hBitmap = CreateBitmap(g_ClientWidth, g_ClientHeight, 1, 32, static_cast<void*>(film->GetBgrBuffer()));
    UpdateCamerasRatio();
    g_IsInitialized = true;
    ClearAndRender();

    std::ofstream file_stream;
    file_stream.open("spectra.txt", std::ofstream::out);
    XYZ_X_MATCHING_FUNCTION.WriteToStream(file_stream);
    file_stream << "\n";
    XYZ_Y_MATCHING_FUNCTION.WriteToStream(file_stream);
    file_stream << "\n";
    XYZ_Z_MATCHING_FUNCTION.WriteToStream(file_stream);
    file_stream << "\n";


    SCOTT_BURNS_R_MATCHING_FUNCTION.WriteToStream(file_stream);
    file_stream << "\n";
    SCOTT_BURNS_G_MATCHING_FUNCTION.WriteToStream(file_stream);
    file_stream << "\n";
    SCOTT_BURNS_B_MATCHING_FUNCTION.WriteToStream(file_stream);
	file_stream.close();


    file_stream.open("spectra_blackbody.txt", std::ofstream::out);

    for (size_t i = 0; i < 20; i++)
    {
        Real temp = Lerp(2000.0f, 32000.0f, i / 20.0f);
        Spectrum<Real, NUM_SPECTRAL_SAMPLES> blackbody{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::FromBlackbody(temp, false) };
        blackbody.WriteToStream(file_stream);
        Vector3<Real> xyz = blackbody.ToXYZ();
        file_stream << "|" << xyz.GetX() << "," << xyz.GetY() << "," << xyz.GetZ();
        if (i != 19)
        {
            file_stream << "\n";
        }
    }

    // Spectrum<Real, NUM_SPECTRAL_SAMPLES> test_red{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::FromXYZ(LinearRGBToXYZ(Vector3<Real>{1, 0, 0}), SpectrumUsage::REFLECTANCE) };
    /*Spectrum<Real, NUM_SPECTRAL_SAMPLES> test_red{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::FromXYZ(Vector3<Real>{1.0f, 0.5f, 0}, SpectrumUsage::REFLECTANCE) };
	test_red.WriteToStream(file_stream);
    file_stream << "\n";
    Spectrum<Real, NUM_SPECTRAL_SAMPLES> test_5000{ Spectrum<Real, NUM_SPECTRAL_SAMPLES>::FromBlackbody(5000, true) };
    test_5000.WriteToStream(file_stream);
    std::cout << test_red.ToXYZ() << std::endl;

    Spectrum<Real, NUM_SPECTRAL_SAMPLES> test_red2{ std::array<Real, NUM_SPECTRAL_SAMPLES>{0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, SpectrumUsage::ILLUMINANT };
    file_stream << "\n";
    test_red2.WriteToStream(file_stream);*/
    file_stream.close();

    file_stream.open("spectra_materials.txt", std::ofstream::out);

    for (size_t i = 0; i < scene->GetNumMaterials(); i++)
    {
        const Material& material = scene->GetMaterial(i);
        material.GetAlbedo().WriteToStream(file_stream);

        if (i != scene->GetNumMaterials() - 1)
        {
            file_stream << "\n";
        }
    }

    file_stream.close();

    /*Vector3<Real> xyz = test_red2.ToXYZ();
	std::cout << "XYZ : " << xyz << "|" << xyz / (xyz.GetX() + xyz.GetY() + xyz.GetZ()) << std::endl;
	std::cout << XYZToLinearRGB(test_red2.ToXYZ()) << std::endl;
	std::cout << XYZ_Y_INTEGRAL << std::endl;*/

    if (output_to_file)
    {
        renderer.Wait();
        film->Resolve();
        std::unique_ptr<ImageOutput> out = ImageOutput::create(output_file_name);
        if (!out)
        {
            return EXIT_FAILURE;
        }

        AOVTypeDesc aov_type = GetAOVType(film->GetAOV());

        CHECK(aov_type != AOVTypeDesc::INVALID, "Invalid AOV type.");

        if (aov_type == AOVTypeDesc::RGB255)
        {
            ImageSpec spec{ static_cast<int>(film->GetWidth()), static_cast<int>(film->GetHeight()), 3, TypeDesc::UINT8 };
            out->open(output_file_name, spec);
            out->write_image(TypeDesc::UINT8, std::get<uint8_t*>(film->GetImageBuffer()));
            out->close();
        }
        else
        {
            ImageSpec spec{ static_cast<int>(film->GetWidth()), static_cast<int>(film->GetHeight()), 3, TypeDesc::FLOAT };
            out->open(output_file_name, spec);
            out->write_image(TypeDesc::FLOAT, std::get<float*>(film->GetImageBuffer()));
            out->close();
        }
    }
    else
    {
        ::ShowWindow(g_hWnd, SW_SHOW);
        MSG msg = {};
        while (msg.message != WM_QUIT)
        {
            if (::PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
            {
                ::TranslateMessage(&msg);
                ::DispatchMessage(&msg);
            }
            else
            {
                UpdateWindow(g_hWnd);
            }
        }
    }

    delete film;
    DeleteObject(hBitmap);
    return EXIT_SUCCESS;
}