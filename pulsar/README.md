<div align="middle">
    <img width="640" height="256" alt="the pulsar wordmark: a grid of pink, padded cells spelling 'pulsar'" src="https://github.com/user-attachments/assets/2eca8726-d9c5-45fc-8102-62582badcb67" />
    <br/>
    <h3>a high-performance reinforcement learning environment engine</h3>
</div>

# Development

Requires `SDL_shadercross`. Download at https://github.com/libsdl-org/SDL_shadercross/actions. Either add to PATH or set CMAKE_PROGRAM_PATH
before building.

Should work across Windows, Linux, and Mac. Primarily tested on LLVM/Clang 23.

Configure with `cmake -B build/` and build with `cmake --build build/ --target pulsar_cli`, or use your IDE of choice.