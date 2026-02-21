/*
  Animal_Shelter_SDE.cpp
  ----------------------
  Software Design & Engineering (Intermediate Enhancement)

  Purpose:
  - A direct, idiomatic C++ conversion of the original Animal_Shelter.py CRUD layer
  - Uses the MongoDB C++ driver (mongocxx / bsoncxx)
  - Adds robust input validation + exception handling (clear, contextual errors)
  - Does NOT include the later Algorithms & Data Structures caching/indexing layer
*/

#include <cstdint>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/builder/basic/kvp.hpp>
#include <bsoncxx/document/value.hpp>
#include <bsoncxx/document/view.hpp>
#include <bsoncxx/json.hpp>

#include <mongocxx/client.hpp>
#include <mongocxx/exception/exception.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>

namespace aac {

struct MongoConfig {
    // Defaults match the original Python file (Animal_Shelter.py).
    std::string user = "aacuser";
    std::string pass = "SNHU1234";
    std::string host = "nv-desktop-services.apporto.com";
    int port = 31062;

    std::string database = "AAC";
    std::string collection = "animals";
};

// Small helper to read environment variables (optional override).
inline std::string env_or(const char* key, const std::string& fallback) {
    if (const char* v = std::getenv(key); v && *v) return std::string(v);
    return fallback;
}

inline int env_or_int(const char* key, int fallback) {
    if (const char* v = std::getenv(key); v && *v) {
        try {
            return std::stoi(v);
        } catch (...) {
            return fallback;
        }
    }
    return fallback;
}

inline MongoConfig load_from_env(MongoConfig cfg = {}) {
    cfg.user       = env_or("AAC_MONGO_USER", cfg.user);
    cfg.pass       = env_or("AAC_MONGO_PASS", cfg.pass);
    cfg.host       = env_or("AAC_MONGO_HOST", cfg.host);
    cfg.port       = env_or_int("AAC_MONGO_PORT", cfg.port);
    cfg.database   = env_or("AAC_MONGO_DB", cfg.database);
    cfg.collection = env_or("AAC_MONGO_COL", cfg.collection);
    return cfg;
}

inline std::string build_uri(const MongoConfig& cfg) {
    // Mirrors: MongoClient('mongodb://%s:%s@%s:%d' % (USER,PASS,HOST,PORT))
    return "mongodb://" + cfg.user + ":" + cfg.pass + "@" + cfg.host + ":" + std::to_string(cfg.port);
}

// Optional: use a single mongocxx::instance across the process.
// In most projects, you’ll create one instance in main(). This guard is safe for library-style use.
class DriverInstanceGuard {
public:
    DriverInstanceGuard() { static mongocxx::instance inst{}; (void)inst; }
};

class AnimalShelter {
public:
    // Mirrors Python __init__ hard-wiring, but allows env override without code changes.
    AnimalShelter()
        : AnimalShelter(load_from_env()) {}

    explicit AnimalShelter(MongoConfig cfg)
        : guard_(),
          cfg_(std::move(cfg)),
          client_(mongocxx::uri{build_uri(cfg_)}),
          db_(client_[cfg_.database]),
          col_(db_[cfg_.collection]) {}

    // CREATE: inserts a new document. Returns true if acknowledged.
    bool create(const bsoncxx::document::view& doc) {
        if (doc.empty()) {
            throw std::invalid_argument("create(): doc is empty (nothing to save)");
        }

        try {
            auto res = col_.insert_one(doc);
            return res && res->result().acknowledged();
        } catch (const mongocxx::exception& e) {
            throw std::runtime_error(std::string("create(): MongoDB insert_one failed: ") + e.what());
        }
    }

    // READ: finds documents matching a query. Returns results as a vector.
    std::vector<bsoncxx::document::value> read(const bsoncxx::document::view& filter) const {
        if (filter.empty()) {
            throw std::invalid_argument("read(): filter is empty");
        }

        try {
            std::vector<bsoncxx::document::value> out;
            auto cursor = col_.find(filter);
            for (auto&& doc : cursor) {
                out.emplace_back(bsoncxx::document::value{doc}); // own memory (safe beyond cursor scope)
            }
            return out;
        } catch (const mongocxx::exception& e) {
            throw std::runtime_error(std::string("read(): MongoDB find failed: ") + e.what());
        }
    }

    // UPDATE: updates documents matching filter using {"$set": update_values}.
    // Returns number of modified documents.
    std::int64_t update(const bsoncxx::document::view& filter,
                        const bsoncxx::document::view& update_values) {
        if (filter.empty()) {
            throw std::invalid_argument("update(): filter is empty");
        }
        if (update_values.empty()) {
            throw std::invalid_argument("update(): update_values is empty");
        }

        using bsoncxx::builder::basic::document;
        using bsoncxx::builder::basic::kvp;

        document update_doc;
        update_doc.append(kvp("$set", update_values));

        try {
            auto res = col_.update_many(filter, update_doc.view());
            return res ? static_cast<std::int64_t>(res->modified_count()) : 0;
        } catch (const mongocxx::exception& e) {
            throw std::runtime_error(std::string("update(): MongoDB update_many failed: ") + e.what());
        }
    }

    // DELETE: deletes documents matching filter.
    // Returns number of deleted documents.
    std::int64_t remove(const bsoncxx::document::view& filter) {
        if (filter.empty()) {
            throw std::invalid_argument("remove(): filter is empty");
        }

        try {
            auto res = col_.delete_many(filter);
            return res ? static_cast<std::int64_t>(res->deleted_count()) : 0;
        } catch (const mongocxx::exception& e) {
            throw std::runtime_error(std::string("remove(): MongoDB delete_many failed: ") + e.what());
        }
    }

    // Convenience accessors (useful for diagnostics / unit tests)
    const MongoConfig& config() const noexcept { return cfg_; }

private:
    DriverInstanceGuard guard_;
    MongoConfig cfg_;
    mongocxx::client client_;
    mongocxx::database db_;
    mongocxx::collection col_;
};

} // namespace aac

/*
  Example usage (optional):

  int main() {
      aac::AnimalShelter shelter;

      using bsoncxx::builder::basic::make_document;
      using bsoncxx::builder::basic::kvp;

      auto ok = shelter.create(make_document(kvp("name", "Fido"), kvp("age_upon_outcome_in_weeks", 12)));
      auto docs = shelter.read(make_document(kvp("name", "Fido")));
      auto modified = shelter.update(make_document(kvp("name", "Fido")),
                                     make_document(kvp("outcome_type", "Adoption")));
      auto deleted = shelter.remove(make_document(kvp("name", "Fido")));
  }
*/
