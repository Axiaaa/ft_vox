{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils"; # Don't forget to add flake-utils to inputs!
  };

  outputs = {
    self,
    nixpkgs,
    flake-utils,
    ...
  }:
    flake-utils.lib.eachDefaultSystem (
      system: let
        pkgs = import nixpkgs {inherit system;};
      in {
        devShells.default = pkgs.mkShell {
          formatter.x86_64-linux = nixpkgs.legacyPackages.${system}.nixfmt-tree;
          packages = [
            pkgs.glslang
            pkgs.gnumake
            pkgs.cmake
            pkgs.glfw
            pkgs.vulkan-headers
            pkgs.vulkan-loader
            pkgs.vulkan-validation-layers
            pkgs.libX11
            pkgs.libxrandr
            pkgs.libxi
            pkgs.libXxf86vm
          ];
          shellHook = ''
            			alias compile="glslang -V shaders/shader.frag -o shaders/frag.spv && glslang -V shaders/shader.vert -o shaders/vert.spv"

            			export LIBS_DIR="librairies"
            			mkdir -p $LIBS_DIR

            # GLM
            			export GLM_NAME="glm"
            			export GLM_DEST="$PWD/$LIBS_DIR/$GLM_NAME"
            			export GLM_REPO="https://github.com/icaven/glm.git"
            			if [ ! -d "$GLM_DEST" ]; then
            				git clone "$GLM_REPO" "$GLM_DEST"
            					cmake 						\
            					-S $GLM_NAME 			\
            					-B $GLM_NAME/build 		\
            					-DGLM_BUILD_TESTS=OFF 	\
            					-DBUILD_SHARED_LIBS=OFF
            					cmake --build $GLM_NAME/build -- all
            					cmake --build $GLM_NAME/build -- install
            					echo "GLM downloaded and installed successfully!"
            			else
            				echo "GLM already downloaded"
            					fi

            # VulkanSDK
            					export SDK_NAME="VulkanSDK"
            					export SDK_DEST="$PWD/$LIBS_DIR/$SDK_NAME"
            					export SDK_ARCH="https://sdk.lunarg.com/sdk/download/1.4.363.0/linux/vulkansdk-linux-x86_64-1.4.363.0.tar.xz"
            					if [ ! -d "$SDK_DEST" ]; then
            						curl "$SDK_ARCH" -o "$SDK_DEST"
            							tar -xf $SDK_DEST
            							rm $SDK_DEST
            							mv 1.4.363.0 $SDK_DEST
            							echo "$SDK_NAME downloaded and extracted successfully!"
            					else
            						echo "$SDK_NAME already downloaded"
            							fi

            # STB image
            							export STB_IMAGE_NAME="stb_image.h"
            							curl -L https://raw.githubusercontent.com/nothings/stb/refs/heads/master/$STB_IMAGE_NAME -o $LIBS_DIR/$STB_IMAGE_NAME

            # Tiny obj loader
            							export TINY_OBJ_LOADER_NAME="tiny_obj_loader.h"
            							curl -L https://raw.githubusercontent.com/tinyobjloader/tinyobjloader/master/$TINY_OBJ_LOADER_NAME -o $LIBS_DIR/$TINY_OBJ_LOADER_NAME
            							fish
          '';
        };
      }
    );
}
