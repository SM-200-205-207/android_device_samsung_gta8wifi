// Android 14 (LineageOS 21) libcodec2_vndk.so and libcodec2_soft_common.so
// already export the HIDL-era C2PooledBlockPool, C2PlatformStorePluginLoader,
// and SimpleC2Component::createLinearBuffer symbols expected by stock blobs.
// Keep libc2_shim_gta8wifi as a minimal shared library to satisfy DT_NEEDED.
extern "C" void __gta8wifi_libc2_shim_stub(void) {}
