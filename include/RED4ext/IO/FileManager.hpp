#pragma once

#include <cstdint>

#include <RED4ext/CString.hpp>
#include <RED4ext/Common.hpp>
#include <RED4ext/Containers/DynArray.hpp>
#include <RED4ext/IO/BaseStream.hpp>
#include <RED4ext/Memory/UniquePtr.hpp>
#include <RED4ext/StringView.hpp>

namespace RED4ext
{
using AbsolutePath = CString;
using DateTime = uint64_t;

struct FileManager
{
    virtual ~FileManager() = default;                                                               // 00
    virtual UniquePtr<BaseStream> CreateFileReader(const AbsolutePath& aPath, uint32_t aFlags) = 0; // 08
    virtual UniquePtr<BaseStream> CreateFileWriter(const AbsolutePath& aPath, uint32_t aFlags) = 0; // 10
    virtual uint64_t GetFileSize(const AbsolutePath& aPath) const = 0;                              // 18
    virtual DateTime GetFileTime(const AbsolutePath& aPath) const = 0;                              // 20
    virtual DateTime GetFileTime(const char* aPath) const = 0;                                      // 28
    virtual uint64_t GetFileTimeStamp(const AbsolutePath& aPath) const = 0;                         // 30
    virtual DateTime GetFolderTimestamp(const AbsolutePath& aPath,
                                        bool aRecursive) const = 0;           // 38
    virtual DynArray<CString> FindFiles(const AbsolutePath& aPath) const = 0; // 40
    virtual void FindFiles(const AbsolutePath& aPath, StringView aPattern, DynArray<AbsolutePath>& aOut,
                           bool aRecursive) = 0; // 48
    virtual void FindDirectories(const AbsolutePath& aPath,
                                 DynArray<AbsolutePath>& aOut) const = 0;           // 50
    virtual DynArray<CString> FindDirectories(const AbsolutePath& aPath) const = 0; // 58
    virtual void FindFilesRelative(const AbsolutePath& aPath, StringView aPattern, StringView aRoot,
                                   DynArray<CString>& aOut,
                                   bool aRecursive) = 0; // 60
    virtual bool CopyFileW(const AbsolutePath& aSource, const AbsolutePath& aDestination,
                           bool aOverwrite) = 0; // 68
    virtual bool MoveFileW(const AbsolutePath& aSource,
                           const AbsolutePath& aDestination) = 0;                // 70
    virtual bool DeleteFileW(const AbsolutePath& aPath) = 0;                     // 78
    virtual bool IsFileReadOnly(const AbsolutePath& aPath) = 0;                  // 80
    virtual bool FileExist(const AbsolutePath& aPath) = 0;                       // 88
    virtual bool SetFileReadOnly(const AbsolutePath& aPath, bool aReadOnly) = 0; // 90
    virtual bool SetFileTime(const AbsolutePath& aPath,
                             const DateTime& aTime) const = 0;                    // 98
    virtual bool CreatePath(const AbsolutePath& aPath) = 0;                       // A0
    virtual bool DeletePath(const AbsolutePath& aPath) = 0;                       // A8
    virtual AbsolutePath GenerateTemporaryFilePath(StringView aPrefix) const = 0; // B0
    virtual void* GetBufferedInputData() = 0;                                     // B8
    virtual const AbsolutePath& GetGameRoot() const = 0;                          // C0
    virtual void* GetAllComponentsStateMap_backCompatibility() = 0;               // C8
    virtual const AbsolutePath& GetContextCacheDirectory() const = 0;             // D0
    virtual AbsolutePath GetCachePatchDirectory() = 0;                            // D8
    virtual AbsolutePath GetModioDirectory() const = 0;                           // E0

    static FileManager* Get();
};
RED4EXT_ASSERT_SIZE(FileManager, 0x8);
} // namespace RED4ext

#ifdef RED4EXT_HEADER_ONLY
#include <RED4ext/IO/FileManager-inl.hpp>
#endif
