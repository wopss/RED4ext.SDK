# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to
[Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Add explicit converting constructors from `Handle<Derived>` to `Handle<Base>` (#226).
- Add `DynArray` constructors for input iterators and containers satisfying `std::ranges::range` concept.
- Add STL-like constructors and methods for `DynArray`, `StaticArray`: `Resize()`, `Insert()`, `Erase()`, etc
- Add `IRenderObject` (#194).
- Add `TRenderPtr<>`, a smart pointer for types inheriting `IRenderObject` (#194).
- Add `IRenderResource` (#194).
- Add parallel jobs support to `JobQueue` (#204).
- Add template utilities on `Variant` to set/get primitive types (#219).
- Add support for game version 2.5 (`RED4EXT_V1_RUNTIME_VERSION_2_50`).
- Add support for game version 2.51 (`RED4EXT_V1_RUNTIME_VERSION_2_51`).
- Add `IOContext` with `RequestCancel()`, used by `ResourceToken`, and named block allocator fields to `Memory::Vault`.
- Add `CStackFrame` destructor and the frame call map fields introduced in 2.5.
- Add `BufferView`, `BufferIterator` and `TDataBuffer` for reading data buffers (#234).
- Add decoded `worldStreamingSector`, `worldCompiledSector`, `worldCompiledNodeInstanceSetupInfoBuffer`,
  `worldCollisionNode`, `worldInstancedMeshNode` and `worldCooked*Node`s (#234).
- Add `ResourceBank`, a TTL based resource cache (#238).
- Add `ResourceLoader::bank` property for accessing the loader's `ResourceBank` (#238).
- Add `StringView` constructor accepting pointer and size (#239).
- Add `DynaArray::push_back` method for compatibility with `std::back_inserter` (#239).
- Add `BlobSpan`, `BlobView`, `BitSetDynamic` native types (#239).
- Add `CProperty` flags: `notSerializable`, `notSerializableInCookedMode`, `onlySerializableInCookedMode` (#239).

### Changed

- Update layouts for game version 2.5: `CBaseFunction` and derived function types (+0x40), `CStackFrame` (0xA8),
  `CBaseEngine`/`CGameEngine`, `CRTTISystem` vtable, `GpuApi::SDeviceData` and `ResourceRequest`.
- Update RTTI-generated structs and enums for game version 2.5.
- Update RTTI-generated structs and enums for game version 2.51.
- Support game version 2.51: update address hashes, and reimplement functions the game now inlines (`TweakDB::Get`,
  native function constructors, `CRTTIScriptReferenceType`, `CStackFrame` destructor, `ISerializable` destructor,
  `JobHandle`/`JobQueue` helpers, `Vault` free, weak reference release, resource token cancel, `LoadAsync` by path,
  D3D12MA `CreateResource`, `CommandListContext::FlushPendingBarriers`).
- Update `CBaseEngine` vtable for game version 2.51, which removed the slot at 0xB8 (`TakeScreenshot` is now at 0xD8).
- `CRTTIScriptReferenceType::New` takes the inner type as `rtti::IType*`.
- Rename `SSwapChainData` members to `backBuffers` (0x68) and `backBufferRtvs` (0x80) to match what they hold.
- Change `ArchiveScope::Mod` enum value according to game version 2.5.
- Increase `DefaultFixedCallbackBufferSize` to 64, the game's `FixedSizeFunction` default capacity since 2.5.
- `DeferredDataBuffer::LoadCopyAsync` passes the new loading flag added in 2.5.
- Move `DynArray`, `StaticArray`, `Span`, and `SortedArray` into respective files in `RED4ext/Containers/`
- Make `DynArray`, `StaticArray`, `Span` fields private, use getter methods instead: `Data()`, `Size()`, etc.
- Rename `Span::GetSize()` to `Span::Size()`
- Rename `ERTTIType` to `rtti::ERTTIType` (#193).
- Rename `CBaseRTTIType` to `rtti::IType` (#193).
- Move `ERTTIType` and `rtti::IType` into respective files in `RED4ext/rtti/` (#193).
- Move render types (`IRenderProxy`, `IRenderResource`, etc.) into respective files in `RED4ext/Rendering/` (#194).
- Rename `ResourceRequest::unk17` property to `updateCache` (#238).
- Update decoded functions of `gameITransactionSystem` (#238).

### Removed

- Remove `ScriptInstance` alias, use `void*` instead (#193).
- Remove implicit boolean conversion for `Span`, use `Span::IsEmpty()` instead.
- Remove `ResourceRequest` constructor in favor of aggregate initialization (#238).
- Remove address hashes of functions that no longer exist in game version 2.51 (`ObjectPackageReader_ctor`,
  `ResourceReference_Fetch`, `ResourceToken_dtor` and the hashes replaced by reimplementations).
- Remove redundant assignment operator for `CName`, which had prevented `CName` from being a trivially copyable (#239).

### Fixed

- Fix `DynArray` to construct elements in raw memory during realloc, shift and
  insert, instead of assigning into uninitialized slots (#233).
- Fix swapped `RBegin`/`REnd` on `DynArray`, `Span` and `StaticArray` (#233).
- Fix `CurveData` values alignment in the buffer (#216).
- Fix `CurveData` buffer initialization (#217, #218).
- Fix `CClass::ToString` address hash (#216).
- Fix `TTypedClass::Assign` to act as copy assignment instead of copy construction (#218).
- Fix `ResourceDepot` layout (`rootPath` at 0x68, size 0xC8).
- Fix `TLS::jobParam` offset (0x1A9) and propagate the group's job param like the game does.
- Fix sizes of `CRenderProxy_Mesh` (0x1E0), `CRenderMesh` (0x160) and `CRenderMorphTargetMesh` (0x170).
- Fix `RawBuffer` move construction and move assignment (#218).
- Fix address hashes for 2.5: `UpdateRegistrar::RegisterUpdate`, `DeferredDataBuffer::LoadCopyAsync`,
  `ISerializable::sub_C0` and `ResourceToken` I/O context destruction.
- Fix `CClass::sub_98` address hash and pass its missing `a5` argument (#235).
- Fix `ISerializable` destructor not removing the object from the global registry (#238).
- Fix `PostLoadParams` layout and size (#239).
- Fix `ResourceDepot::GetAllocator` return type (#239).
- Fix `DynArray` constructor, `DynArray::Insert` and `DynArray::Assign` where `std::input_iterator` was incorrectly
  treated as a bidirectional iterator (#239).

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

[unreleased]: https://github.com/wopss/RED4ext.SDK/compare/1.0.0...HEAD
[1.0.0]: https://github.com/wopss/RED4ext.SDK/releases/tag/1.0.0
