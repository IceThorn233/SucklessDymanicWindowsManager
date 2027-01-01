CMAKE := cmake

conf:
	cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=TRUE

dwm: conf
	cmake --build build

inst: dwm
	cmake --install build --prefix /usr

uninst: dwm inst
	cat build/install_manifest.txt | xargs rm -rf

clean:
	rm -rf build

all: dwm
