# Vulkan-ValidationLayers
git clone https://github.com/KhronosGroup/Vulkan-ValidationLayers.git
cd Vulkan-ValidationLayers
cmake -S . -B build -D BUILD_WERROR=ON -D BUILD_TESTS=ON -D CMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug # make coffee because it takes fuckin ages

# GLM
git clone https://github.com/g-truc/glm.git
cd glm/
cmake \
    -DGLM_BUILD_TESTS=OFF \
    -DBUILD_SHARED_LIBS=OFF \
    -B build .
cmake --build build -- all
cmake --build build -- install 


#VERY VERY IMPORTANT SECRET LINE (it doesnt work without it lol)
export VK_LAYER_PATH=./Vulkan-ValidationLayers/build/layers/