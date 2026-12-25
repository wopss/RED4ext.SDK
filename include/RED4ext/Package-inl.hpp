#ifdef RED4EXT_STATIC_LIB
#include <RED4ext/Package.hpp>
#endif

#include <RED4ext/Detail/AddressHashes.hpp>
#include <RED4ext/Relocation.hpp>

RED4EXT_INLINE uint64_t RED4ext::PackageStream::Read(void* aData, uint64_t aSize)
{
    position += OnRead(aData, aSize, position);

    return position;
}

RED4EXT_INLINE uint64_t RED4ext::PackageStream::Write(void* aData, uint64_t aSize)
{
    if (aSize)
    {
        position += OnWrite(aData, aSize, position);
    }

    return position;
}

RED4EXT_INLINE void RED4ext::PackageStream::Seek(uint64_t aOffset)
{
    position = OnSeek(aOffset);
}

RED4EXT_INLINE RED4ext::PackageLayoutLoader::PackageLayoutLoader(void* aBuffer, uint32_t aSize)
    : buffer(aBuffer)
    , size(aSize)
{
}

RED4EXT_INLINE RED4ext::PackageLayoutLoader::PackageLayoutLoader(const DeferredDataBuffer& aBuffer)
    : buffer(aBuffer.raw->data)
    , size(aBuffer.raw->size)
{
}

RED4EXT_INLINE RED4ext::PackageLayoutLoader::PackageLayoutLoader(const DataBuffer& aBuffer)
    : buffer(aBuffer.buffer.data)
    , size(aBuffer.buffer.size)
{
}

RED4EXT_INLINE RED4ext::PackageLayoutLoader::PackageLayoutLoader(const RawBuffer& aBuffer)
    : buffer(aBuffer.data)
    , size(aBuffer.size)
{
}

RED4EXT_INLINE bool RED4ext::PackageLayoutLoader::IsEmpty() const
{
    return !buffer;
}

RED4EXT_INLINE void RED4ext::PackageLayoutLoader::Load(Package& aOut)
{
    using func_t = void (*)(PackageLayoutLoader*, Package&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::PackageLayoutLoader_Load);

    func(this, aOut);
}

RED4EXT_INLINE RED4ext::EntityLayout::EntityLayout()
    : entityIndex(-1)
{
}

RED4EXT_INLINE bool RED4ext::EntityLayout::IsEmpty() const
{
    return cruids.IsEmpty();
}

RED4EXT_INLINE void RED4ext::EntityLayoutLoader::OnReadUserLayout(uint32_t aVersion, PackageStream& aStream)
{
    using func_t = void (*)(EntityLayoutLoader*, uint32_t, PackageStream&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::EntityLayoutLoader_OnReadUserLayout);

    func(this, aVersion, aStream);
}

RED4EXT_INLINE void RED4ext::EntityLayoutLoader::Load()
{
    using func_t = void (*)(EntityLayoutLoader*, EntityLayout&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::EntityLayoutLoader_Load);

    func(this, layout);
}

RED4EXT_INLINE void RED4ext::EntityLayoutLoader::Load(EntityLayout& aOut)
{
    using func_t = void (*)(EntityLayoutLoader*, EntityLayout&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::EntityLayoutLoader_Load);

    func(this, aOut);
}

RED4EXT_INLINE RED4ext::PackageObjectLoaderParameter::PackageObjectLoaderParameter(const Package& aHeader)
    : package(aHeader)
    , loader(ResourceLoader::Get())
    , disablePostLoad(false)
    , disableImports(false)
    , disablePreInitialization(false)
    , unk63(0)
    , unk64(0)
{
}

RED4EXT_INLINE RED4ext::PackageObjectLoaderParameter::PackageObjectLoaderParameter(const EntityLayout& aHeader)
    : PackageObjectLoaderParameter(aHeader.package)
{
}

RED4EXT_INLINE RED4ext::PackageObjectLoader::PackageObjectLoader(const PackageObjectLoaderParameter& aParams)
    : loader(nullptr)
    , disablePostLoad(false)
    , disableImports(false)
    , disablePreInitialization(false)
    , unkBB(0)
    , unkBC(0)
{
    using func_t = void (*)(PackageObjectLoader*, const PackageObjectLoaderParameter&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::PackageObjectLoader_Initialize);

    func(this, aParams);
}

RED4EXT_INLINE void RED4ext::PackageObjectLoader::LoadSync()
{
    using func_t = void (*)(PackageObjectLoader*);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::PackageObjectLoader_LoadSync);

    func(this);
}

RED4EXT_INLINE RED4ext::JobHandle RED4ext::PackageObjectLoader::LoadAsync()
{
    using func_t = void (*)(PackageObjectLoader*, JobHandle&);
    static UniversalRelocFunc<func_t> func(Detail::AddressHashes::PackageObjectLoader_LoadAsync);

    JobHandle job;
    func(this, job);

    return job;
}
