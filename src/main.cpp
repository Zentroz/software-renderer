#include<iostream>
#include<algorithm>

#include<core/time.h> 
#include<core/math.h> 
#include<render/model.h> 
#include<platform/window.h> 

#define RGBTOUINT( r, g, b ) r << 16 | g << 8 | b
constexpr uint32_t Black = 0 << 16 | 0 << 8 | 0;
constexpr uint32_t White = 255 << 16 | 255 << 8 | 255;
constexpr uint32_t Red = 255 << 16 | 0 << 8 | 0;
constexpr uint32_t Green = 0 << 16 | 255 << 8 | 0;
constexpr uint32_t Blue = 0 << 16 | 0 << 8 | 255;

void DrawLine(int x0, int y0, int x1, int y1, uint32_t color, Frame& frame);
void RasterizeTriangleBoundingBox(vec2 a, vec2 b, vec2 c, uint32_t color, Frame& frame);
void RasterizeTriangleScanline(vec2 a, vec2 b, vec2 c, uint32_t color, Frame& frame);

struct Triangle {
    vec3 a;
    vec3 b;
    vec3 c;
    uint32_t color;
};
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

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    Window window(1280, 720, hInstance);
    Time time;

    time.Start();

    auto lastTitleUpdateTime = time.GetTimeElasped();
    Model model("assets/Shotgun.obj");

    Frame frame = window.GetFrame();

    float aspectRatio = (float)frame.width / (float)frame.height;

    mat4x4 proj = ProjectionMatrix(60.0, aspectRatio, 0.1f, 100.0f);

    vec3 cameraPosition = { 0, 0, 0 };
    vec3 lightPosition = { 2, 1, 0 };

    std::vector<Triangle> trianglesToRaster = {};
    trianglesToRaster.reserve(model.GetIndicesCount() / 3);

    while (window.IsRunning()) {
        window.PollEvents();
        time.Update();
        
        // Updating window title every sec
        if ((time.GetTimeElasped() - lastTitleUpdateTime) >= 1.0f) {
            float dt = time.GetDeltaTime();

            float fps = (dt > 0.0f) ? (1.0f / dt) : 0.0f;
            auto windowTitle = std::string("Renderer - FPS: ") + std::to_string(static_cast<int>(fps));
            SetWindowTextW(window.GetHWND(), std::wstring(windowTitle.begin(), windowTitle.end()).c_str());

            lastTitleUpdateTime = time.GetTimeElasped();
        }

        trianglesToRaster.clear();

        //size_t triangleCount = _countof(cubeVerts) / 3;
        size_t triangleCount = model.GetIndicesCount() / 3;
        auto vertices = model.GetVertices();
        auto indices = model.GetIndices();
        for (size_t i = 0; i < triangleCount; i++)
        {
            size_t baseIndex = i * 3;

            vec3 verts[] = {
                vertices[indices[baseIndex + 0]],
                vertices[indices[baseIndex + 1]],
                vertices[indices[baseIndex + 2]]
            };

            float es = time.GetTimeElasped();

            for (size_t i = 0; i < 3; i++)
            {
                vec4 vert = { verts[i].x, verts[i].y, verts[i].z, 1 };

                //vert = MultiplyMatrixVector(vert, RotateXMatrix(es));
                vert = MultiplyMatrixVector(vert, RotateYMatrix(es));
                vert = MultiplyMatrixVector(vert, TranslationMatrix({ 0, -1, 15 }));

                verts[i] = { vert.x, vert.y, vert.z };
            }

            vec3 normal, lineA, lineB;
            lineA = verts[1] - verts[0];
            lineB = verts[2] - verts[0];
            normal = CrossProduct(lineA, lineB);
            normal.Normalize();

            vec3 directionFromCam = verts[0] - cameraPosition;
            float dotProduct = DotProduct(normal, directionFromCam);

            vec3 directionFromLight = lightPosition - verts[0];
            directionFromLight.Normalize();
            float nDotL = DotProduct(normal, directionFromLight);

            float ambient = 0.3f;

            uint32_t color = (uint8_t)(255 * std::max(ambient, nDotL)) << 16 | (uint8_t)(255 * std::max(ambient, nDotL)) << 8 | (uint8_t)(255 * std::max(ambient, nDotL));

            if (dotProduct < 0.0f) {
                Triangle tri {};
                tri.color = color;

                for (size_t i = 0; i < 3; i++)
                {
                    vec4 clipPos = MultiplyMatrixVector({ verts[i].x, verts[i].y, verts[i].z, 1 }, proj);

                    if (clipPos.w != 0.0f) {
                        clipPos.x /= clipPos.w;
                        clipPos.y /= clipPos.w;
                    }

                    clipPos.x = (clipPos.x + 1.0f) * 0.5f * frame.width;
                    clipPos.y = (clipPos.y + 1.0f) * 0.5f * frame.height;

                    if (i == 0)
                        tri.a = { clipPos.x, clipPos.y, clipPos.z };
                    else if (i == 1)
                        tri.b = { clipPos.x, clipPos.y, clipPos.z };
                    else
                        tri.c = { clipPos.x, clipPos.y, clipPos.z };
                }

                trianglesToRaster.push_back(tri);
            }
        }
        
        frame.Clear(25 / 3, 148 / 3, 255 / 3);

        std::sort(trianglesToRaster.begin(), trianglesToRaster.end(), [](Triangle& a, Triangle& b) {
            float zA = (a.a.z + a.b.z + a.c.z) / 3.0f;
            float zB = (b.a.z + b.b.z + b.c.z) / 3.0f;

            return zA > zB;
        });

        uint32_t color = Red;
        triangleCount = trianglesToRaster.size();
        for (size_t i = 0; i < triangleCount; i++)
        {
            vec2 a = { trianglesToRaster[i].a.x, trianglesToRaster[i].a.y };
            vec2 b = { trianglesToRaster[i].b.x, trianglesToRaster[i].b.y };
            vec2 c = { trianglesToRaster[i].c.x, trianglesToRaster[i].c.y };

            DrawLine(a.x, a.y, b.x, b.y, Red, frame);
            DrawLine(b.x, b.y, c.x, c.y, Red, frame);
            DrawLine(c.x, c.y, a.x, a.y, Red, frame);
            /*
            RasterizeTriangleBoundingBox(a, b, c, trianglesToRaster[i].color, frame);
            */
        }

        window.UpdateWindow();
    }

	return 0;
}
float SignedTriangleArea(const vec2 a, const vec2 b, const vec2 c) {
    return ((b.y - a.y) * (b.x + a.x) + (c.y - b.y) * (c.x + b.x) + (a.y - c.y) * (a.x + c.x)) * 0.5f;
}
void RasterizeTriangleBoundingBox(vec2 a, vec2 b, vec2 c, uint32_t color, Frame& frame) {
    float totalArea = SignedTriangleArea(a, b, c);

    if (abs(totalArea) < 1.0)
        return;

    float invTotalArea = 1.0f / totalArea;

    float bbMinX = std::min(std::min(a.x, b.x), c.x);
    float bbMinY = std::min(std::min(a.y, b.y), c.y);
    float bbMaxX = std::max(std::max(a.x, b.x), c.x);
    float bbMaxY = std::max(std::max(a.y, b.y), c.y);

    int minX = std::max(0, (int)std::floor(bbMinX));
    int minY = std::max(0, (int)std::floor(bbMinY));
    int maxX = std::min((int)frame.width - 1, (int)std::ceil(bbMaxX));
    int maxY = std::min((int)frame.height - 1, (int)std::ceil(bbMaxY));

    for (int y = minY; y <= maxY; ++y)
    {
        for (int x = minX; x <= maxX; ++x)
        {
            vec2 p = { x, y };

            float u = SignedTriangleArea(b, c, p) * invTotalArea;
            float v = SignedTriangleArea(c, a, p) * invTotalArea;
            float w = SignedTriangleArea(a, b, p) * invTotalArea;

            if (u < 0.0 || v < 0.0 || w < 0.0 || u > 1.0 || v > 1.0 || w > 1.0)
                continue;

            frame.Set(x, y, color);
        }
    }
}
void DrawLine(int x0, int y0, int x1, int y1, uint32_t color, Frame& frame) {
    auto pixels = reinterpret_cast<uint32_t*>(frame.pixels);

    bool steep = std::abs(x0 - x1) < std::abs(y0 - y1);
    if (steep) {
        std::swap(x0, y0);
        std::swap(x1, y1);
    }

    if (x0 > x1) {
        std::swap(x0, x1);
        std::swap(y0, y1);
    }
    for (int x = x0; x <= x1; x++) {
        float t = (x - x0) / static_cast<float>(x1 - x0);
        int y = std::round(y0 + (y1 - y0) * t);

        if (steep) {
            if (x < 0 || x >= frame.height || y < 0 || y >= frame.width)
                continue;

            pixels[x * frame.width + y] = color;
        }
        else
        {
            if (x < 0 || x >= frame.width || y < 0 || y >= frame.height)
                continue;

            pixels[y * frame.width + x] = color;
        }
    }
}

#pragma region Ras
//#include<tuple>
void RasterizeTriangleScanline(vec2 a, vec2 b, vec2 c, uint32_t color, Frame& frame) {
    double totalArea = SignedTriangleArea(a, b, c);
    if (totalArea < 1.0)
        return;

    double invTotalArea = 1 / totalArea;

    if (a.y > b.y) std::swap(a, b);
    if (a.y > c.y) std::swap(a, c);
    if (b.y > c.y) std::swap(b, c); 

    /*
    const auto frag = [&](float x, float y, std::tuple<bool, uint32_t>& out) -> void {
            
        vec2 p = { x, y };

        float u = SignedTriangleArea(b, c, p) * invTotalArea;
        float v = SignedTriangleArea(c, a, p) * invTotalArea;
        float w = SignedTriangleArea(a, b, p) * invTotalArea;
        
        double upper = 0.9f;
        double lower = 0.1f;

        if ((u <= upper && v <= upper && w <= upper) && (u >= lower && v >= lower && w >= lower)) {
            std::get<0>(out) = false;
            return;
        }
            
        std::get<0>(out) = true;
        std::get<1>(out) = color;
    };
    */

    std::tuple<bool, uint32_t> output;
    int total_height = c.y - a.y;
    if (a.y != b.y) {
        int segment_height = b.y - a.y;

        for (int y = a.y; y <= b.y; y++) {
            int x1 = a.x + ((c.x - a.x) * (y - a.y)) / total_height;
            int x2 = a.x + ((b.x - a.x) * (y - a.y)) / segment_height;

            for (size_t x = std::min(x1, x2); x < std::max(x1, x2); x++) {
                if (x < 0 || y < 0 || x >= frame.width || y >= frame.width) continue;

                frame.Set(x, y, color);
            }
        }
    }
    if (b.y != c.y) {
        int segment_height = c.y - b.y;
        for (int y = b.y; y <= c.y; y++) {
            int x1 = a.x + ((c.x - a.x) * (y - a.y)) / total_height;
            int x2 = b.x + ((c.x - b.x) * (y - b.y)) / segment_height;
            for (int x = std::min(x1, x2); x < std::max(x1, x2); x++) {
                if (x < 0 || y < 0 || x >= frame.width || y >= frame.width) continue;

                frame.Set(x, y, color);
            }
        }
    }
}


#pragma endregion
