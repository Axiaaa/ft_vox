CFLAGS = -std=c++23 -O2
LDFLAGS = -lglfw -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi
SRC= gpu.cpp main.cpp


VulkanTest: main.cpp
	g++ $(CFLAGS) -o VulkanTest $(SRC) $(LDFLAGS)

debug: main.cpp
	g++ $(CFLAGS) -o VulkanTest $(SRC) $(LDFLAGS) -DNDEBUG=1

.PHONY: test clean

test: VulkanTest
	. VulkanSDK/setup-env.sh && ./VulkanTest 

clean:
	rm -f VulkanTest