#include <rocksdb/db.h>
#include <rocksdb/cache.h>
#include <rocksdb/options.h>
#include <rocksdb/slice.h>
#include <memory>
#include <string>
#include <merklecpp.h>

#if defined(OS_WIN)
inline std::string kDBPath = "C:\\Windows\\TEMP\\rocksdb";
#else
inline std::string kDBPath = "/tmp/rocksdb";
#endif

class db_core {
    std::unique_ptr<rocksdb::DB> db;
    rocksdb::Options options;

    db_core();
    db_core(std::string path, rocksdb::Options options);
    ~db_core();
};