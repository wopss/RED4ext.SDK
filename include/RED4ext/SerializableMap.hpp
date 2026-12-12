#pragma once

#include <RED4ext/Handle.hpp>
#include <RED4ext/HashMap.hpp>
#include <RED4ext/Relocation.hpp>
#include <RED4ext/SharedSpinLock.hpp>

namespace RED4ext
{
struct SerializableMap
{
    void Register(uint64_t aID, const WeakHandle<ISerializable>& aObject)
    {
        if (enabled && !aObject.Expired())
        {
            std::unique_lock writeLock(lock);

            map.InsertOrAssign(aID, aObject);
        }
    }

    void Unregister(uint64_t aID)
    {
        if (enabled)
        {
            std::unique_lock writeLock(lock);

            map.Remove(aID);
        }
    }

    bool Find(uint64_t aID, WeakHandle<ISerializable>& aOut)
    {
        std::shared_lock readLock(lock);

        const auto it = map.Get(aID);

        if (!it)
        {
            return false;
        }

        aOut = *it;
        return true;
    }

    void Collect(DynArray<WeakHandle<ISerializable>>& aOut)
    {
        std::shared_lock readLock(lock);

        aOut.Reserve(map.size);

        map.ForEach([&aOut](auto aID, auto& aObject) {
            aOut.PushBack(aObject);
        });
    }

    static SerializableMap* Get()
    {
        static UniversalRelocPtr<SerializableMap*> instance(Detail::AddressHashes::SerializableMap);
        return instance;
    }

    SharedSpinLock lock;                              // 00
    HashMap<uint64_t, WeakHandle<ISerializable>> map; // 08
    uint8_t enabled;                                  // 38
};
RED4EXT_ASSERT_SIZE(SerializableMap, 0x40);
RED4EXT_ASSERT_OFFSET(SerializableMap, lock, 0x0);
RED4EXT_ASSERT_OFFSET(SerializableMap, map, 0x8);
RED4EXT_ASSERT_OFFSET(SerializableMap, enabled, 0x38);
}
