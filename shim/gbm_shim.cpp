// Android 14 (LineageOS 21) libui.so already exports the legacy
// GraphicBufferMapper::lock and unlock symbols expected by stock blobs.
// Keep libui_shim_gta8wifi as a minimal shared library to satisfy DT_NEEDED.
extern "C" void __gta8wifi_libui_shim_stub(void) {}
