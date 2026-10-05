CFLAGS = -std=c++23 -O2
LDFLAGS = -lglfw -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi
SRC= gpu.cpp main.cpp


VulkanTest: main.cpp
	g++ $(CFLAGS) -o VulkanTest $(SRC) $(LDFLAGS) -DNDEBUG=0

debug: main.cpp
	g++ $(CFLAGS) -o VulkanTest $(SRC) $(LDFLAGS) -DNDEBUG=1

.PHONY: test clean

test: VulkanTest
	@VK_LAYER_PATH=./Vulkan-ValidationLayers/build/layers/ ./VulkanTest 

clean:
	rm -f VulkanTest