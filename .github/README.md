# llama-cpp-API
## Description
This API is used for other apps to request some local AI model running in an specific port of a local computer. 
It is executed in the client side, so you must have the server already running. 
**NOTE:** The current state of the project only allows me to access the AI model in the same computer. For future commits, this will be changed.

## Llama-server setup
In order to this API to run, you must setup first the server (the computer containing the model you want).
For this example, I'll be running **Qwen3 8B** in my own laptop. 

For seting up the server, follow the steps shown in the official llama-cpp site:
    https://llama-cpp.com/getting-started/#how-to-install-llama-cpp-on-linux

However, I'll write each of the steps below.
**NOTES:** 
1. Since I am using an Arch based Linux OS, the steps below will only be applicable for Linux. Consider reaching out the official site of llama-cpp for a different OS.
2. Also, llama.cpp is able to run models only using CPU and RAM (no GPU needed). However, it is recommended to use a dedicated GPU. In my case, I will configure it to use the (Nvidia) GPU.

### 1. Install Required Dependencies
Install all required dependencies.
    sudo pacman -Syu 
    sudo pacman -S git base-devel cmake
### 2. Clone the llama.cpp Repository and Create a Build Directory
First, you must clone the repo from the following link, leading to ggml-org repository.
    https://github.com/ggml-org/llama.cpp
Create a build directory in the repository.
    cd llama.cpp
    mkdir build
### 3. Download CUDA Toolkit
If you already have installed the CUDA Toolkit, you can skip this step.
    sudo pacman -S cuda
### 4. Build binaries
This will compile the binaries.
    cmake -B build -DGGML_CUDA=ON
    cmake --build build --config Release
### 5. Download AI Model
This will depend on the AI model you want and the hardware setting of your computer. I highly recommend asking an AI to help you choose the AI model that best fits to your requirements.
    curl -L -O https://huggingface.co/Qwen/Qwen3-8B-GGUF/resolve/main/Qwen3-8B-Q4_K_M.gguf
### 6. Run the server
Once the binaries are compiled and the model is downloaded you can start the server. 
This will be accesible in the port 8080.
Accesible in the IP 127.0.0.1.
With a context window of 8192.
And using the number of layers in the graphic card of 99.
    /build/bin/llama-server Qwen3-8B-Q4_K_M.gguf --host 127.0.0.1 --port 8080 -c 8192 -ngl 99
If any possible question about the parameters, you can run:
    /build/bin/llama-server --help
    