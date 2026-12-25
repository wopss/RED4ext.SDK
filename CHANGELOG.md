# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to
[Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Add support for game version 2.51, use `RED4EXT_V1_RUNTIME_VERSION_2_51` to
  target it (#241).
- Add `IOContext` class (#241).
- Add `Free()` method to `Memory::Vault` class (#241).
- Add `CScriptNativeFunctionMap` class (#241).
- Add `Detail::SetVtbl()` function (#241).
- Add `FileManager`, an interface for accessing the file system (#250).
- Add `CScriptedDataEnvironment` representing compiled script blob (#250).
- Add `CScriptDataBinder` responsible for linking and creating script data (#250).
- Add `ModEnv` representing a script mod environment (#250).
- Add `ArchiveScope::PatchBase` and `ArchiveScope::PatchExtra` (#250).

### Changed

- Update RTTI-generated structs and enums for game version 2.51 (#241).
- Rename `SSwapChainData::backBufferRtvs` to `backBuffers` (#241).
- Change type of `SSwapChainData::backBuffers` to `ComPtr<ID3D12Resource>` (#241).
- Rename `SSwapChainData::backBufferUavs` to `backBufferRtvs` (#241).
- Rename `ScriptingFunction_t` to `NativeFunction` (#241).
- Change `NativeFunction` last parameter to `const rtti::IType*` (#241).
- Split `CString::length` into the `length` and `storage` bit-fields (#241).
- Rename `ResourceToken::unk38` to `ioContext` (#241).
- Change type of `ResourceToken::ioContext` to `SharedPtr<IOContext>` (#241).
- Rename `EntityLayout::rootIndex` to `entityIndex` (#250).

### Removed

- Remove `ArchiveScope::Patch` (#250).

## [1.1.0] - 2026-12-09

### Added

- Add support for game version 2.5, use `RED4EXT_V1_RUNTIME_VERSION_2_50` to
  target it (#227).
- Add `DynArray` constructors for input iterators and containers satisfying
  `std::ranges::range` concept (#180).
- Add STL-like constructors and methods for `DynArray`, `StaticArray`:
  `Resize()`, `Insert()`, `Erase()`, etc. (#180).
- Add `IRenderObject` (#194).
- Add `TRenderPtr<>`, a smart pointer for types inheriting `IRenderObject`
  (#194).
- Add `IRenderResource` (#194).
- Add parallel jobs support to `JobQueue` (#204).
- Add template utilities on `Variant` to set/get primitive types (#219).
- Add explicit converting constructors from `Handle<Derived>` to `Handle<Base>`
  (#226).
- Add `BufferView`, `BufferIterator` and `TDataBuffer` for reading data buffers
  (#234).
- Add decoded `worldStreamingSector`, `worldCompiledSector`,
  `worldCompiledNodeInstanceSetupInfoBuffer`, `worldCollisionNode`,
  `worldInstancedMeshNode` and `worldCooked*Node`s (#234).
- Add `ResourceBank`, a TTL-based resource cache (#238).
- Add `ResourceLoader::bank` property for accessing the loader's `ResourceBank`
  (#238).
- Add `StringView` constructor accepting pointer and size (#239).
- Add `DynArray::push_back` method for compatibility with `std::back_inserter`
  (#239).
- Add `BlobSpan`, `BlobView`, `BitSetDynamic` native types (#239).
- Add `CProperty` flags: `notSerializable`, `notSerializableInCookedMode`,
  `onlySerializableInCookedMode` (#239).
- Add implicit conversion operators from `SharedPtr<Derived>` to
  `SharedPtr<Base>` (#240).
- Add `PackageStream`, `PackageReadStream`, `PackageSerializer`,
  `PackageReader`, `PackageTableOfContent`, `PackageTableOfContentReader`,
  `PackageResourceIterator`, `PackageTableReader`,
  `PackageTypeSerializerDictionary`, `PackageErrorReporter`,
  `PackageObjectLoaderJobDispatcher`, `PackageResourceImportType` and
  `PackageSerializeTypeParameter` (#240).

### Changed

- Move `DynArray`, `StaticArray`, `Span`, and `SortedArray` into respective
  files in `RED4ext/Containers/` (#180).
- Make `DynArray`, `StaticArray`, `Span` fields private, use getter methods
  instead: `Data()`, `Size()`, etc. (#180).
- Rename `Span::GetSize()` to `Span::Size()` (#180).
- Rename `ERTTIType` to `rtti::ERTTIType` (#193).
- Rename `CBaseRTTIType` to `rtti::IType` (#193).
- Move `ERTTIType` and `rtti::IType` into respective files in `RED4ext/rtti/`
  (#193).
- Move render types (`IRenderProxy`, `IRenderResource`, etc.) into respective
  files in `RED4ext/Rendering/` (#194).
- Make `CStackFrame` non-copyable (#227).
- Increase `DefaultFixedCallbackBufferSize` to `64` (#227).
- Update RTTI-generated structs and enums for game version 2.5 (#232).
- Change `ArchiveScope::Mod` value from `4` to `6` (#232).
- Rename `ResourceRequest::unk17` property to `updateCache` (#238).
- Update decoded functions of `gameITransactionSystem` (#238).
- Rename `PackageHeader` to `Package` (#240).
- Rename `PackageReader` to `PackageLayoutLoader` (#240).
- Rename `ObjectPackageHeader` to `EntityLayout` (#240).
- Rename `ObjectPackageReader` to `EntityLayoutLoader` (#240).
- Rename `ObjectPackageExtractorParams` to `PackageObjectLoaderParameter`
  (#240).
- Rename `ObjectPackageExtractor` to `PackageObjectLoader` (#240).
- Replace `PackageObjectLoader` unknown fields (`unkF0` - `unk118`) with typed
  `UniquePtr`s, so its destructor releases the owned objects (#240).

### Removed

- Remove implicit boolean conversion for `Span`, use `Span::IsEmpty()` instead
  (#180).
- Remove `ScriptInstance` alias, use `void*` instead (#193).
- Remove `ResourceRequest` constructor in favor of aggregate initialization
  (#238).
- Remove redundant assignment operator for `CName`, which had prevented it from
  being trivially copyable (#239).
- Remove redundant assignment operator for `NodeRef`, which had prevented it
  from being trivially copyable (#240).

### Fixed

- Fix `CurveData` values alignment in the buffer (#216).
- Fix `CClass::ToString` address hash (#216).
- Fix `CurveData` buffer initialization (#217, #218).
- Fix `TTypedClass::Assign` to act as copy assignment instead of copy
  construction (#218).
- Fix `RawBuffer` move construction and move assignment (#218).
- Fix `DynArray` to construct elements in raw memory during realloc, shift and
  insert, instead of assigning into uninitialized slots (#233).
- Fix swapped `RBegin`/`REnd` on `DynArray`, `Span` and `StaticArray` (#233).
- Fix `CClass::sub_98` address hash and pass its missing `a5` argument (#235).
- Fix `ISerializable` destructor not removing the object from the global
  registry (#238).
- Fix `PostLoadParams` layout and size (#239).
- Fix `ResourceDepot::GetAllocator` return type (#239).
- Fix `DynArray` constructor, `DynArray::Insert` and `DynArray::Assign` where
  `std::input_iterator` was incorrectly treated as a bidirectional iterator
  (#239).

## [1.0.0] - 2026-03-09

- Initial release.

**Migrating from HEAD to 1.0.0**:

If you consumed the SDK at HEAD prior to the 1.0.0 release, please note the
following breaking changes and update your code accordingly:

- The version shim has been removed, you must now explicitly specify the loader
  API version. Update your types and includes to use the `v1` namespace:
  - Rename `RED4ext::PluginInfo` to `RED4ext::v1::PluginInfo` (include
    `RED4ext/Api/v1/PluginInfo.hpp`).
  - Rename `RED4ext::PluginHandle` to `RED4ext::v1::PluginHandle` (include
    `RED4ext/Api/v1/PluginHandle.hpp`).
  - Rename `RED4ext::EMainReason` to `RED4ext::v1::EMainReason` (include
    `RED4ext/Api/v1/EMainReason.hpp`).
  - Rename `RED4ext::Sdk` to `RED4ext::v1::Sdk` (include
    `RED4ext/Api/v1/Sdk.hpp`).
- The naming scheme for several macros and defines has changed:
  - Replace all `RED4EXT_V1_RUNTIME_*` defines with
    `RED4EXT_V1_RUNTIME_VERSION_*` (for example, replace
    `RED4EXT_V1_RUNTIME_2_31` with `RED4EXT_V1_RUNTIME_VERSION_2_31` or
    `RED4EXT_RUNTIME_LATEST` with `RED4EXT_V1_RUNTIME_VERSION_LATEST`).
  - Replace `RED4EXT_API_VERSION_LATEST` with `RED4EXT_API_VERSION_1`.
  - Replace `RED4EXT_V1_SDK_LATEST` with `RED4EXT_V1_SDK_VERSION_CURRENT`.
  - Replace `RED4EXT_SEMVER` with `RED4EXT_V1_SEMVER`.
- Remove any usage of `RED4EXT_V1_SDK_0_*_0`, as these defines no longer exist.
- All classes and methods that were previously marked as deprecated have been
  removed.

[unreleased]: https://github.com/wopss/RED4ext.SDK/compare/1.1.0...HEAD
[1.1.0]: https://github.com/wopss/RED4ext.SDK/compare/1.0.0...1.1.0
[1.0.0]: https://github.com/wopss/RED4ext.SDK/releases/tag/1.0.0
