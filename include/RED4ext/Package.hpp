#pragma once

#include <cstdint>
#include <utility>

#include <RED4ext/Common.hpp>
#include <RED4ext/Containers/Span.hpp>
#include <RED4ext/Memory/UniquePtr.hpp>
#include <RED4ext/NativeTypes.hpp>
#include <RED4ext/ResourceLoader.hpp>

namespace RED4ext
{
struct Package
{
    struct Chunk
    {
        uint32_t typeID;
        uint32_t offset;
    };
    RED4EXT_ASSERT_SIZE(Chunk, 0x8);

    struct Name
    {
        uint32_t offset : 24;
        uint32_t size : 8;
    };
    RED4EXT_ASSERT_SIZE(Name, 0x4);

    struct Import
    {
        uint32_t offset : 23;
        uint32_t size : 8;
        uint32_t sync : 1;
    };
    RED4EXT_ASSERT_SIZE(Import, 0x4);

    uint8_t version;      // 00
    uint8_t unk01;        // 01
    uint16_t unk02;       // 02
    Span<Chunk> root;     // 08
    Span<Chunk> chunks;   // 18
    Span<Name> names;     // 28
    Span<Import> imports; // 38
    void* buffer;         // 48
    uint32_t size;        // 50
};
RED4EXT_ASSERT_SIZE(Package, 0x58);
RED4EXT_ASSERT_OFFSET(Package, version, 0x0);
RED4EXT_ASSERT_OFFSET(Package, unk01, 0x1);
RED4EXT_ASSERT_OFFSET(Package, unk02, 0x2);
RED4EXT_ASSERT_OFFSET(Package, root, 0x8);
RED4EXT_ASSERT_OFFSET(Package, chunks, 0x18);
RED4EXT_ASSERT_OFFSET(Package, names, 0x28);
RED4EXT_ASSERT_OFFSET(Package, imports, 0x38);
RED4EXT_ASSERT_OFFSET(Package, buffer, 0x48);
RED4EXT_ASSERT_OFFSET(Package, size, 0x50);

struct PackageTableReader
{
    DynArray<Handle<ISerializable>> objects;        // 00
    DynArray<SharedPtr<ResourceToken<>>> resources; // 10
    DynArray<uint32_t> unkE0;                       // 20
};
RED4EXT_ASSERT_SIZE(PackageTableReader, 0x30);
RED4EXT_ASSERT_OFFSET(PackageTableReader, objects, 0x0);
RED4EXT_ASSERT_OFFSET(PackageTableReader, resources, 0x10);
RED4EXT_ASSERT_OFFSET(PackageTableReader, unkE0, 0x20);

struct PackageTypeSerializerDictionary
{
    using AllocatorType = Memory::EngineAllocator;

    void* baseSerializers[static_cast<size_t>(rtti::ERTTIType::Count)]; // 00
    void* customSerializers;                                            // 88
};
RED4EXT_ASSERT_SIZE(PackageTypeSerializerDictionary, 0x90);
RED4EXT_ASSERT_OFFSET(PackageTypeSerializerDictionary, baseSerializers, 0x0);
RED4EXT_ASSERT_OFFSET(PackageTypeSerializerDictionary, customSerializers, 0x88);

struct PackageErrorReporter
{
    using AllocatorType = Memory::EngineAllocator;

    struct PropertyMissingContext
    {
        CName propertyName;    // 00
        Variant propertyValue; // 08
    };
    RED4EXT_ASSERT_SIZE(PropertyMissingContext, 0x20);
    RED4EXT_ASSERT_OFFSET(PropertyMissingContext, propertyName, 0x0);
    RED4EXT_ASSERT_OFFSET(PropertyMissingContext, propertyValue, 0x8);

    struct PropertyMismatchContext
    {
        CProperty* property;   // 00
        CName propertyName;    // 08
        Variant propertyValue; // 10
    };
    RED4EXT_ASSERT_SIZE(PropertyMismatchContext, 0x28);
    RED4EXT_ASSERT_OFFSET(PropertyMismatchContext, property, 0x0);
    RED4EXT_ASSERT_OFFSET(PropertyMismatchContext, propertyName, 0x8);
    RED4EXT_ASSERT_OFFSET(PropertyMismatchContext, propertyValue, 0x10);

    struct PropertyUnknownContext
    {
        CClass* parentType; // 00
        CName propertyName; // 08
        CName propertyType; // 10
    };
    RED4EXT_ASSERT_SIZE(PropertyUnknownContext, 0x18);
    RED4EXT_ASSERT_OFFSET(PropertyUnknownContext, parentType, 0x0);
    RED4EXT_ASSERT_OFFSET(PropertyUnknownContext, propertyName, 0x8);
    RED4EXT_ASSERT_OFFSET(PropertyUnknownContext, propertyType, 0x10);

    DynArray<std::pair<Handle<ISerializable>, PropertyMissingContext>> missing;   // 00
    DynArray<std::pair<Handle<ISerializable>, PropertyMismatchContext>> mismatch; // 10
    DynArray<PropertyUnknownContext> unknown;                                     // 20
    Handle<ISerializable> current;                                                // 30
    bool hasErrors;                                                               // 40
};
RED4EXT_ASSERT_SIZE(PackageErrorReporter, 0x48);
RED4EXT_ASSERT_OFFSET(PackageErrorReporter, missing, 0x0);
RED4EXT_ASSERT_OFFSET(PackageErrorReporter, mismatch, 0x10);
RED4EXT_ASSERT_OFFSET(PackageErrorReporter, unknown, 0x20);
RED4EXT_ASSERT_OFFSET(PackageErrorReporter, current, 0x30);
RED4EXT_ASSERT_OFFSET(PackageErrorReporter, hasErrors, 0x40);

enum class PackageResourceImportType : uint8_t
{
    ResourceAsyncReference = 0,
    ResourceReference = 1,
};
RED4EXT_ASSERT_SIZE(PackageResourceImportType, 0x1);

struct PackageTableOfContent
{
    using AllocatorType = Memory::EngineAllocator;

    virtual ~PackageTableOfContent() = 0;                                                           // 00
    virtual uint32_t OnMapName(CName aName) = 0;                                                    // 08
    virtual uint32_t OnMapObject(const ISerializable* aObject, const void* aDefault) = 0;           // 10
    virtual uint32_t OnMapResource(const ResourcePath& aPath, PackageResourceImportType aType) = 0; // 18
    virtual CName OnUnmapName(uint32_t aIndex) const = 0;                                           // 20
    virtual void OnUnmapObject(uint32_t aIndex, Handle<ISerializable>& aHandle) const = 0;          // 28
    virtual ResourcePath OnUnmapResource(uint32_t aIndex, ResourceToken<>& aToken) const = 0;       // 30
    virtual uint32_t OnRemapName(uint32_t aIndex) = 0;                                              // 38
    virtual uint32_t OnRemapResource(uint32_t aIndex, PackageResourceImportType aType) = 0;         // 40
    virtual uint32_t OnRemapObject(uint32_t aIndex) = 0;                                            // 48

    uint8_t unk00[0x30]; // 00
};
RED4EXT_ASSERT_SIZE(PackageTableOfContent, 0x38);

struct PackageResourceIterator
{
    uint8_t unk00[0x20]; // 00
};
RED4EXT_ASSERT_SIZE(PackageResourceIterator, 0x20);

struct PackageTableOfContentReader : PackageTableOfContent
{
    Package* package;                         // 38
    PackageTableReader* tableReader;          // 40
    PackageResourceIterator resourceIterator; // 48
};
RED4EXT_ASSERT_SIZE(PackageTableOfContentReader, 0x68);
RED4EXT_ASSERT_OFFSET(PackageTableOfContentReader, package, 0x38);
RED4EXT_ASSERT_OFFSET(PackageTableOfContentReader, tableReader, 0x40);
RED4EXT_ASSERT_OFFSET(PackageTableOfContentReader, resourceIterator, 0x48);

struct PackageStream
{
    using AllocatorType = Memory::EngineAllocator;

    virtual ~PackageStream() = default;                                          // 00
    virtual uint64_t OnRead(void* aData, uint64_t aSize, uint64_t aOffset) = 0;  // 08
    virtual uint64_t OnWrite(void* aData, uint64_t aSize, uint64_t aOffset) = 0; // 10
    virtual uint64_t OnSeek(uint64_t aOffset) = 0;                               // 18

    uint64_t Read(void* aData, uint64_t aSize);
    uint64_t Write(void* aData, uint64_t aSize);
    void Seek(uint64_t aOffset);

    uint64_t position{}; // 08
};
RED4EXT_ASSERT_SIZE(PackageStream, 0x10);
RED4EXT_ASSERT_OFFSET(PackageStream, position, 0x8);

struct PackageReadStream : PackageStream
{
    BlobView data; // 10
};
RED4EXT_ASSERT_SIZE(PackageReadStream, 0x20);
RED4EXT_ASSERT_OFFSET(PackageReadStream, data, 0x10);

struct PackageSerializeTypeParameter;

struct PackageSerializer
{
    using AllocatorType = Memory::EngineAllocator;

    virtual ~PackageSerializer() = default;                                        // 00
    virtual void OnSerialize(void* aData, uint64_t aSize) = 0;                     // 28
    virtual bool OnSerializeType(const PackageSerializeTypeParameter& aParam) = 0; // 30
    virtual void OnPropertyPreWrite(uint32_t aIndex) = 0;                          // 08
    virtual void OnPropertyPreWrite(CName aName) = 0;                              // 10
    virtual void OnPropertyPostWrite(uint32_t aIndex, bool aUnk) = 0;              // 18
    virtual void OnPropertyPostWrite(CName aName, bool aUnk) = 0;                  // 20
};
RED4EXT_ASSERT_SIZE(PackageSerializer, 0x8);

struct PackageReader : PackageSerializer
{
    uint16_t version;                             // 08 - Package::version
    uint16_t unk0A;                               // 0A - Package::unk01
    PackageTableOfContentReader* tocReader;       // 10
    PackageStream* stream;                        // 18
    PackageTypeSerializerDictionary* serializers; // 20
    PackageErrorReporter* errorReporter;          // 28
    Memory::IAllocator* allocator;                // 30
    bool unk38;                                   // 38 - Package::unk02 bit 1
};
RED4EXT_ASSERT_SIZE(PackageReader, 0x40);
RED4EXT_ASSERT_OFFSET(PackageReader, tocReader, 0x10);
RED4EXT_ASSERT_OFFSET(PackageReader, stream, 0x18);
RED4EXT_ASSERT_OFFSET(PackageReader, serializers, 0x20);
RED4EXT_ASSERT_OFFSET(PackageReader, errorReporter, 0x28);

struct PackageLayoutLoader
{
    PackageLayoutLoader(void* aBuffer, uint32_t aSize);
    PackageLayoutLoader(const DeferredDataBuffer& aBuffer);
    PackageLayoutLoader(const DataBuffer& aBuffer);
    PackageLayoutLoader(const RawBuffer& aBuffer);

    virtual ~PackageLayoutLoader() = default;                                     // 00
    virtual void OnReadUserLayout(uint32_t aVersion, PackageStream& aStream) = 0; // 08

    void Load(Package& aOut);

    [[nodiscard]] bool IsEmpty() const;

    void* buffer;  // 08
    uint32_t size; // 10
};
RED4EXT_ASSERT_SIZE(PackageLayoutLoader, 0x18);
RED4EXT_ASSERT_OFFSET(PackageLayoutLoader, buffer, 0x8);
RED4EXT_ASSERT_OFFSET(PackageLayoutLoader, size, 0x10);

struct EntityLayout
{
    EntityLayout();

    [[nodiscard]] bool IsEmpty() const;

    int16_t rootIndex;  // 00 - Set to 0 if package contains root Entity, otherwise -1
    Span<CRUID> cruids; // 08
    Package package;    // 18
};
RED4EXT_ASSERT_SIZE(EntityLayout, 0x70);
RED4EXT_ASSERT_OFFSET(EntityLayout, rootIndex, 0x0);
RED4EXT_ASSERT_OFFSET(EntityLayout, cruids, 0x8);
RED4EXT_ASSERT_OFFSET(EntityLayout, package, 0x18);

struct EntityLayoutLoader : PackageLayoutLoader
{
    using PackageLayoutLoader::PackageLayoutLoader;

    ~EntityLayoutLoader() override = default;                                  // 00
    void OnReadUserLayout(uint32_t aVersion, PackageStream& aStream) override; // 08

    void Load();
    void Load(EntityLayout& aOut);

    EntityLayout layout; // 18
};
RED4EXT_ASSERT_SIZE(EntityLayoutLoader, 0x88);
RED4EXT_ASSERT_OFFSET(EntityLayoutLoader, layout, 0x18);

struct PackageObjectLoader;

struct PackageObjectLoaderJobDispatcher
{
    using AllocatorType = Memory::EngineAllocator;

    PackageObjectLoader* loader; // 00
};
RED4EXT_ASSERT_SIZE(PackageObjectLoaderJobDispatcher, 0x8);

struct PackageObjectLoaderParameter
{
    PackageObjectLoaderParameter(const EntityLayout& aHeader);
    PackageObjectLoaderParameter(const Package& aHeader);

    Package package;               // 00
    ResourceLoader* loader;        // 58
    bool disablePostLoad;          // 60 - See ObjectPackageExtractor
    bool disableImports;           // 61 - See ObjectPackageExtractor
    bool disablePreInitialization; // 62 - See ObjectPackageExtractor
    uint8_t unk63;                 // 63
    uint8_t unk64;                 // 64
    BitSetDynamic unk68;           // 68
    RawBuffer unk80;               // 80 - Moved to ObjectPackageExtractor in ctor
};
RED4EXT_ASSERT_SIZE(PackageObjectLoaderParameter, 0xA0);
RED4EXT_ASSERT_OFFSET(PackageObjectLoaderParameter, loader, 0x58);
RED4EXT_ASSERT_OFFSET(PackageObjectLoaderParameter, disablePostLoad, 0x60);
RED4EXT_ASSERT_OFFSET(PackageObjectLoaderParameter, disableImports, 0x61);
RED4EXT_ASSERT_OFFSET(PackageObjectLoaderParameter, disablePreInitialization, 0x62);
RED4EXT_ASSERT_OFFSET(PackageObjectLoaderParameter, unk68, 0x68);
RED4EXT_ASSERT_OFFSET(PackageObjectLoaderParameter, unk80, 0x80);

struct PackageObjectLoader
{
    using AllocatorType = Memory::EngineAllocator;

    PackageObjectLoader(const PackageObjectLoaderParameter& aParams);

    void LoadSync();
    JobHandle LoadAsync();

    WeakPtr<PackageObjectLoader> self;                         // 00
    Package package;                                           // 10
    BitSetDynamic unk68;                                       // 68
    RawBuffer unk80;                                           // 80
    ResourceLoader* loader;                                    // A0
    DynArray<Handle<ISerializable>> results;                   // A8
    bool disablePostLoad;                                      // B8 - Don't call serializable->PostLoad()
    bool disableImports;                                       // B9 - Don't load resource references
    bool disablePreInitialization;                             // BA - Don't call pre-initilization during PostLoad()
    uint8_t unkBB;                                             // BB
    uint8_t unkBC;                                             // BC
    PackageTableReader tableReader;                            // C0
    UniquePtr<PackageTableOfContentReader> tocReader;          // F0
    UniquePtr<PackageReader> packageReader;                    // F8
    UniquePtr<PackageReadStream> stream;                       // 100
    UniquePtr<PackageTypeSerializerDictionary> serializers;    // 108
    UniquePtr<PackageErrorReporter> errorReporter;             // 110
    UniquePtr<PackageObjectLoaderJobDispatcher> jobDispatcher; // 118
};
RED4EXT_ASSERT_SIZE(PackageObjectLoader, 0x120);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, package, 0x10);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, unk68, 0x68);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, unk80, 0x80);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, results, 0xA8);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, disablePostLoad, 0xB8);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, disableImports, 0xB9);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, disablePreInitialization, 0xBA);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, tableReader, 0xC0);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, tocReader, 0xF0);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, packageReader, 0xF8);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, stream, 0x100);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, serializers, 0x108);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, errorReporter, 0x110);
RED4EXT_ASSERT_OFFSET(PackageObjectLoader, jobDispatcher, 0x118);

using PackageHeader [[deprecated("Use 'Package' instead.")]] = Package;
using ObjectPackageHeader [[deprecated("Use 'EntityLayout' instead.")]] = EntityLayout;
using ObjectPackageReader [[deprecated("Use 'EntityLayoutLoader' instead.")]] = EntityLayoutLoader;
using ObjectPackageExtractorParams [[deprecated("Use 'PackageObjectLoaderParameter' instead.")]] =
    PackageObjectLoaderParameter;
using ObjectPackageExtractor [[deprecated("Use 'PackageObjectLoader' instead.")]] = PackageObjectLoader;
} // namespace RED4ext

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/Package-inl.hpp>
#endif
