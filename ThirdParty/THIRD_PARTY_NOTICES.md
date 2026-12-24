# Third-party notices

RA-enabled XM8 builds include the following source dependencies:

| Component | Version | License |
|---|---|---|
| SDL2 | 2.32.10 | zlib |
| rcheevos | 12.3.0 | MIT |
| SQLite | 3.53.0 | Public Domain |
| stb_image | 2.30 | MIT OR Public Domain |

The Android APK also includes the following binary libraries from Maven.
Their license text is `Licenses/Apache-2.0.txt`.

| Component | Version | License |
|---|---|---|
| AndroidX (annotation, annotation-experimental, arch core, collection, concurrent-futures, core, documentfile, interpolator, lifecycle, profileinstaller, startup, tracing, versionedparcelable, window) | core 1.13.1, documentfile 1.0.1, window 1.4.0 and their dependencies | Apache-2.0 |
| Kotlin standard library | 2.2.10 | Apache-2.0 |
| kotlinx.coroutines | 1.7.3 | Apache-2.0 |
| JetBrains annotations | 23.0.0 | Apache-2.0 |
| JSpecify | 1.0.0 | Apache-2.0 |
| Guava ListenableFuture | 1.0 | Apache-2.0 |

The distribution also contains xBRZ, whose source files identify GPLv3, while
the XM8 repository root contains the GPLv2 text. All corresponding license
texts are included in the `Licenses` directory of the RA-enabled application
bundle. See `ThirdParty/README.md` and `ThirdParty/versions.json` in the source
distribution for provenance and checksums.
