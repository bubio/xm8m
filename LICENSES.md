# XM8M components and licenses

This is the public dependency manifest for XM8M distributions. Exact RA source
pins and checksums are also recorded in `ThirdParty/versions.json`. The complete
license texts and notices in `LICENSE`, `Source/Filter/xBRZ/License.txt`,
`ThirdParty/THIRD_PARTY_NOTICES.md`, and `ThirdParty/licenses/` must accompany
every distribution. `Apache-2.0.txt` is needed only in the Android APK, the
only distribution that contains the Apache-2.0 libraries.

| Component | Bundled version | License | Upstream |
|---|---|---|---|
| XM8M / XM8-derived emulator core | XM8M 2.0.0; XM8 lineage based on 1.70 | Repository `LICENSE` (GPL-2.0 text); see bundled notices | http://retropc.net/pi/xm8/index.html |
| SDL2 | 2.32.10 | zlib License | https://github.com/libsdl-org/SDL |
| xBRZ | bundled snapshot; source does not declare a release version | GPL-3.0 with the exception stated in its source/license | https://sourceforge.net/projects/xbrz/ |
| rcheevos | 12.3.0 (`e9ca3694c862b61235595176dac4b22677848c93`) | MIT | https://github.com/RetroAchievements/rcheevos |
| SQLite | 3.53.0 | Public Domain | https://www.sqlite.org/ |
| stb_image | 2.30 (`31c1ad37456438565541f4919958214b6e762fb4`) | MIT or Public Domain | https://github.com/nothings/stb |
| AndroidX libraries (Android only) | core 1.13.1, documentfile 1.0.1, window 1.4.0 and their dependencies | Apache-2.0 | https://developer.android.com/jetpack/androidx |
| Kotlin standard library and kotlinx.coroutines (Android only, via AndroidX) | kotlin-stdlib 2.2.10, kotlinx-coroutines 1.7.3 | Apache-2.0 | https://github.com/JetBrains/kotlin, https://github.com/Kotlin/kotlinx.coroutines |
| JetBrains annotations, JSpecify, Guava ListenableFuture (Android only, via AndroidX) | annotations 23.0.0, jspecify 1.0.0, listenablefuture 1.0 | Apache-2.0 | https://github.com/JetBrains/java-annotations, https://github.com/jspecify/jspecify, https://github.com/google/guava |

XM8M is completely free and non-commercial. It has no advertising, in-app
purchases, paid editions, or feature-bearing donation rewards.

This manifest preserves the licenses asserted by each source component and is
not a substitute for legal advice about the combined work.
