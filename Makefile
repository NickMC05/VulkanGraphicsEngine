include .env

CFLAGS = -std=c++17 -I. -I"include" -I"$(VULKAN_SDK_PATH)/include" -I"include/glfw-3.5.1.bin.WIN64/include" -I"$(TINYOBJ_PATH)"
LDFLAGS = -L"include/glfw-3.5.1.bin.WIN64/lib-mingw-w64" -lglfw3 "$(VULKAN_SDK_PATH)/lib/vulkan-1.lib" -lgdi32 -luser32 -lshell32
GLSLC = "$(VULKAN_SDK_PATH)\Bin\glslc.exe"

SHADER_SOURCES = $(wildcard shaders/*.vert shaders/*.frag)
SHADER_OUTPUTS = $(SHADER_SOURCES:%=%.spv)

a.out.exe: $(wildcard src/engine/*.cpp) $(wildcard src/engine/*.h) $(SHADER_OUTPUTS)
	g++ $(CFLAGS) -o a.out.exe $(wildcard src/engine/*.cpp) $(LDFLAGS)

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
