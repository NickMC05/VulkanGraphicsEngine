include .env

CFLAGS = -std=c++17 -I. -I"$(VULKAN_SDK_PATH)/include" -I"include/glfw-3.5.1.bin.WIN64/include"
LDFLAGS = -L"include/glfw-3.5.1.bin.WIN64/lib-mingw-w64" -lglfw3 "$(VULKAN_SDK_PATH)/lib/vulkan-1.lib" -lgdi32 -luser32 -lshell32

a.out.exe: *.cpp *.h
	g++ $(CFLAGS) -o a.out.exe *.cpp $(LDFLAGS)

.PHONY: test clean

test: a.out.exe
	./a.out.exe

clean:
	if exist a.out.exe del /q a.out.exe
	if exist a.out del /q a.out