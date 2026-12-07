#include "animations.h"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <string>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

namespace {

void glfw_error(int code, const char* description) {
    std::fprintf(stderr, "glfw error %d: %s\n", code, description);
}

int run_smoke() {
    for (const std::string& name : animation_names()) {
        auto anim = make_animation(name, 80, 24);
        std::string last;
        for (int i = 0; i < 60; ++i) last = anim->frame(1.0 / 60.0);
        std::printf("%-10s %zu bytes\n", name.c_str(), last.size());
    }
    return 0;
}

void load_mono_font(ImGuiIO& io) {
    const char* candidates[] = {
        "C:/Windows/Fonts/consola.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
        "/System/Library/Fonts/Menlo.ttc",
    };
    for (const char* path : candidates) {
        if (!std::filesystem::exists(path)) continue;
        if (io.Fonts->AddFontFromFileTTF(path, 16.0f)) return;
    }
    io.Fonts->AddFontDefault();
}

}  // namespace

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--smoke") return run_smoke();

    glfwSetErrorCallback(glfw_error);
    if (!glfwInit()) return 1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    GLFWwindow* window = glfwCreateWindow(1280, 800, "ascii-anim", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    ImGui::StyleColorsDark();
    load_mono_font(io);

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    int selected = 0;
    int fps = 60;
    bool paused = false;
    int grid_w = 0;
    int grid_h = 0;
    double acc = 0.0;
    double last_time = glfwGetTime();
    std::string current;
    std::string last_frame;
    std::unique_ptr<Animation> anim;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGui::Begin("ascii-anim", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                         ImGuiWindowFlags_NoSavedSettings);

        ImGui::SetNextItemWidth(220);
        if (ImGui::BeginCombo("animacion", animation_names()[selected].c_str())) {
            for (int i = 0; i < static_cast<int>(animation_names().size()); ++i) {
                if (ImGui::Selectable(animation_names()[i].c_str(), i == selected)) selected = i;
            }
            ImGui::EndCombo();
        }
        ImGui::SameLine();
        ImGui::SetNextItemWidth(180);
        ImGui::SliderInt("fps", &fps, 10, 120);
        ImGui::SameLine();
        ImGui::Checkbox("pausa", &paused);

        const ImVec2 avail = ImGui::GetContentRegionAvail();
        ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(6, 10, 8, 255));
        ImGui::BeginChild("screen", avail, true,
                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        ImDrawList* draw = ImGui::GetWindowDrawList();
        const ImVec2 origin = ImGui::GetCursorScreenPos();
        const ImVec2 inner = ImGui::GetContentRegionAvail();
        const float cell_w = ImGui::CalcTextSize("M").x;
        const float cell_h = ImGui::GetTextLineHeight();
        const int nw = std::max(20, static_cast<int>(inner.x / cell_w));
        const int nh = std::max(8, static_cast<int>(inner.y / cell_h));
        const std::string& chosen = animation_names()[selected];

        if (nw != grid_w || nh != grid_h || chosen != current) {
            grid_w = nw;
            grid_h = nh;
            current = chosen;
            anim = make_animation(current, grid_w, grid_h);
            last_frame = anim->frame(0.0);
            acc = 0.0;
        }

        const double now = glfwGetTime();
        const double real_dt = std::min(now - last_time, 0.1);
        last_time = now;
        if (!paused) {
            acc += real_dt;
            const double step = 1.0 / fps;
            int steps = 0;
            while (acc >= step && steps < 8) {
                last_frame = anim->frame(step);
                acc -= step;
                ++steps;
            }
        }

        const ImU32 color = IM_COL32(120, 255, 150, 255);
        size_t pos = 0;
        for (int row = 0; row < grid_h; ++row) {
            const size_t end = last_frame.find('\n', pos);
            const size_t stop = end == std::string::npos ? last_frame.size() : end;
            draw->AddText(ImVec2(origin.x, origin.y + row * cell_h), color,
                          last_frame.c_str() + pos, last_frame.c_str() + stop);
            if (end == std::string::npos) break;
            pos = end + 1;
        }

        ImGui::EndChild();
        ImGui::PopStyleColor();
        ImGui::End();

        ImGui::Render();
        int display_w = 0;
        int display_h = 0;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.02f, 0.03f, 0.02f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
