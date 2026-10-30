include .env

CFLAGS = -std=c++17 -I. -I"src/engine" -I"src/engine/systems" -I"include" -I"include/imgui" -I"include/imgui/backends" -I"$(VULKAN_SDK_PATH)/include" -I"include/glfw-3.5.1.bin.WIN64/include" -I"$(TINYOBJ_PATH)"
LDFLAGS = -L"include/glfw-3.5.1.bin.WIN64/lib-mingw-w64" -lglfw3 "$(VULKAN_SDK_PATH)/lib/vulkan-1.lib" -lgdi32 -luser32 -lshell32
GLSLC = "$(VULKAN_SDK_PATH)\Bin\glslc.exe"

SHADER_SOURCES = $(wildcard shaders/*.vert shaders/*.frag)
SHADER_OUTPUTS = $(SHADER_SOURCES:%=%.spv)
ENGINE_SOURCES = $(wildcard src/engine/*.cpp src/engine/systems/*.cpp) include/imgui/imgui.cpp include/imgui/imgui_draw.cpp include/imgui/imgui_tables.cpp include/imgui/imgui_widgets.cpp include/imgui/backends/imgui_impl_glfw.cpp include/imgui/backends/imgui_impl_vulkan.cpp
ENGINE_HEADERS = $(wildcard src/engine/*.h src/engine/systems/*.h)

a.out.exe: $(ENGINE_SOURCES) $(ENGINE_HEADERS) $(SHADER_OUTPUTS)
	g++ $(CFLAGS) -o a.out.exe $(ENGINE_SOURCES) $(LDFLAGS)

shaders/%.vert.spv: shaders/%.vert
	$(GLSLC) $< -o $@

shaders/%.frag.spv: shaders/%.frag
	$(GLSLC) $< -o $@

.PHONY: test clean shaders

test: a.out.exe
	./a.out.exe

shaders: $(SHADER_OUTPUTS)

clean:
	if exist a.out.exe del /q a.out.exe
	if exist a.out del /q a.out
	for %%f in (shaders\*.spv) do if exist "%%f" del /q "%%f"
