#include<iostream>
#include<algorithm>
#include<list>

#include<core/time.h> 
#include<core/math.h> 
#include<render/model.h> 
#include<render/renderer.h> 
#include<platform/window.h> 
#include<world/procedual_world.h> 
#include<render/render_functions.h> 

vec3 cubeVerts[] = {
    // SOUTH
    { 0.0f, 0.0f, 0.0f },    { 0.0f, 1.0f, 0.0f },    { 1.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },    { 1.0f, 1.0f, 0.0f },    { 1.0f, 0.0f, 0.0f },

    // EAST                                                      
    { 1.0f, 0.0f, 0.0f },    { 1.0f, 1.0f, 0.0f },    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 0.0f },    { 1.0f, 1.0f, 1.0f },    { 1.0f, 0.0f, 1.0f },

    // NORTH                                                     
    { 1.0f, 0.0f, 1.0f },    { 1.0f, 1.0f, 1.0f },    { 0.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 1.0f },    { 0.0f, 1.0f, 1.0f },    { 0.0f, 0.0f, 1.0f },

    // WEST                                                      
    { 0.0f, 0.0f, 1.0f },    { 0.0f, 1.0f, 1.0f },    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f },    { 0.0f, 1.0f, 0.0f },    { 0.0f, 0.0f, 0.0f },

    // TOP                                                       
    { 0.0f, 1.0f, 0.0f },    { 0.0f, 1.0f, 1.0f },    { 1.0f, 1.0f, 1.0f },
    { 0.0f, 1.0f, 0.0f },    { 1.0f, 1.0f, 1.0f },    { 1.0f, 1.0f, 0.0f },

    // BOTTOM                                                    
    { 1.0f, 0.0f, 1.0f },    { 0.0f, 0.0f, 1.0f },    { 0.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 1.0f },    { 0.0f, 0.0f, 0.0f },    { 1.0f, 0.0f, 0.0f },
};

const int START_SCREEN_WIDTH = 640;
const int START_SCREEN_HEIGHT = 360;

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    Window window(START_SCREEN_WIDTH, START_SCREEN_HEIGHT, hInstance);
    Time time{};
    Renderer renderer{};
    Camera camera({ 0, 2, -12 }, START_SCREEN_WIDTH, START_SCREEN_HEIGHT, 60, 0.1f, 50.0f);
    ProcedualWorld world;
    time.Start();
    world.GenerateMesh();

    auto lastTitleUpdateTime = time.GetTimeElasped();
    Model model("assets/tree_scene.obj");

    //size_t downscale = 6;
    ColorTexture2D screenTexture(window.GetScreenWidth(), window.GetScreenHeight());
    //ColorTexture2D renderTexture(window.GetScreenWidth() / downscale, window.GetScreenHeight() / downscale);

    camera.screenWidth = (float)screenTexture.width; camera.screenHeight = (float)screenTexture.height;

    auto bricksTex = LoadTexture("assets/blocks1.png");
    auto stone = LoadTexture("assets/Stone.png");

    while (window.IsRunning()) {
        window.PollEvents();
        time.Update();
        
        // Updating window title every sec with current FPS
        if ((time.GetTimeElasped() - lastTitleUpdateTime) >= 1.0f) {
            float dt = time.GetDeltaTime();

            float fps = (dt > 0.0f) ? (1.0f / dt) : 0.0f;
            auto windowTitle = std::string("Renderer - FPS: ") + std::to_string(static_cast<int>(fps));
            SetWindowTextW(window.GetHWND(), std::wstring(windowTitle.begin(), windowTitle.end()).c_str());

            lastTitleUpdateTime = time.GetTimeElasped();
        }

        // Recreating screen texture if screen size changes
        if (screenTexture.width != window.GetScreenWidth() || screenTexture.height != window.GetScreenHeight()) {
            screenTexture.Release();
            //renderTexture.Release();

            screenTexture = ColorTexture2D(window.GetScreenWidth(), window.GetScreenHeight());
            //renderTexture = ColorTexture2D(window.GetScreenWidth() / downscale, window.GetScreenHeight() / downscale);

            camera.screenWidth = (float)screenTexture.width; camera.screenHeight = (float)screenTexture.height;
        }

        // Preparing rendering
        screenTexture.Clear(55, 75, 125);

        renderer.SetOuputTexture(&screenTexture);
        renderer.SetCamera(camera);

        // Rendering Scene
        renderer.SubmitMesh(model.GetMesh(0), bricksTex, ScalingMatrix({ 0.75, 0.75, 0.75 }) * TranslationMatrix({0, - 2, 0}));
        renderer.SubmitMesh(model.GetMesh(1), stone, ScalingMatrix({0.5, 0.5, 0.5}) * RotateYMatrix(time.GetTimeElasped()) * TranslationMatrix({ 0, -1 + sin(time.GetTimeElasped()) * -0.5f, 0 }));
        renderer.Render();

        // Upscale to screen size
        //UpscaleTextureNN(renderTexture, screenTexture);

        // Uploading to screen
        window.UpdateScreenPixels(screenTexture.pixels);
        window.UpdateWindow();
    }

	return 0;
}