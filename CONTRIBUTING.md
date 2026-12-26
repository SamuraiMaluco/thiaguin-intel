## THIAGUIN-INTEL — Intel XeSS and Arc B580 improvements

Hi everyone! I'm Thiaguin, and I'd like to share my contribution to the Lichii emulator.

This project builds upon the existing XeSS work from #1814, with additional changes intended to improve compatibility, stability, and performance on Intel Arc GPUs.

### Changes

- Intel XeSS Super Resolution integration.
- Vulkan compatibility and synchronization improvements.
- XeSS quality preset handling.
- Upscaler initialization and fallback handling.
- Camera motion and texture LOD adjustments.
- Windows compilation compatibility fixes.
- Additional XeSS policy tests and technical documentation.

### Development environment

- GPU: Intel Arc B580 12 GB
- Operating system: Windows
- Graphics API: Vulkan
- Compiler: Clang-cl
- Build configuration: Release

### Validation

- [x] Windows Release compilation successful.
- [x] Ocarina of Time Remake launched and played successfully.
- [ ] Confirm active XeSS execution through runtime logs.
- [ ] Complete Windows test suite validation.
- [ ] Complete performance and frametime benchmarks.
- [ ] Review compatibility with the latest upstream changes.

### Credits

This contribution builds upon the original XeSS implementation developed by @nahianabir and the work of the Lichii development team.

I would appreciate feedback and guidance on how best to incorporate these improvements into the existing XeSS contribution without duplicating development efforts.

Thank you for your amazing work on Lichii!
