#pragma once

namespace okx {

// Started by the launcher's shader screen (--okx_prepare_shaders, --okx_shader_progress).
bool PreparingShaders();

// Before the renderer opens its storage: deletes another version's shader
// cache and adds the shipped shader list to an empty one.
void PrepareShaderCache();

// In prepare mode: reports progress and exits once the stored pipelines are made.
void BeginShaderPreparation();

// Once per guest frame (hooks_frame.cpp).
void OnGuestFrame();

}  // namespace okx
