!/bin/bash

# GLM
git clone https://github.com/g-truc/glm.git
cd glm/
cmake \
    -DGLM_BUILD_TESTS=OFF \
    -DBUILD_SHARED_LIBS=OFF \
    -B build .
cmake --build build -- all
cmake --build build -- install 


curl https://sdk.lunarg.com/sdk/download/1.4.363.0/linux/vulkansdk-linux-x86_64-1.4.363.0.tar.xz -o VulkanSDK
tar -xf VulkanSDK
rm VulkanSDK
mv 1.4.363.0 VulkanSDK
