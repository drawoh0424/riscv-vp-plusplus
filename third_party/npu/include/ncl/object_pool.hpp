#pragma once

#include "std.hpp"

#ifndef container_of
#define container_of(ptr, dtype, member) \
    reinterpret_cast<dtype *>((unsigned long)ptr - (unsigned long)&(reinterpret_cast<dtype *>(0)->member))
#endif

namespace cps {

template <typename Tobj, unsigned BIN_SIZE = 8>
class ObjectPool {
public:
    typedef Tobj value_type;

    ObjectPool() : used_one_(nullptr), free_one_(nullptr) {}
    ~ObjectPool() {
        Chunk *h;
        Chunk *p = used_one_;
        while (p) {
            h = p->next;
            this->free(&(p->data));
            p = h;
        }
        h = nullptr;
        p = free_one_;
        while (p) {
            if (p->isFirst()) {
                auto q = p->next;
                p->next = h;
                h = p;
                p = q;
            } else {
                p = p->next;
            }
        }
        p = h;
        while (p) {
            h = p->next;
            ::free(p);
            p = h;
        }
    }

public:
    template <typename ...Targ>
    Tobj *malloc(Targ... args) {
        Chunk *chunk = nullptr;
        {
            std::lock_guard<std::mutex> lock(mtx_);
#if NCL_DEBUG
            alloc_num_++;
#endif
            if (free_one_) {
                chunk = free_one_;
                free_one_ = removeChunk(free_one_, chunk);
            } else {
                chunk = reinterpret_cast<Chunk *>(::calloc(BIN_SIZE, sizeof(Chunk)));
                for (auto i = 1u; i < BIN_SIZE; ++i) {
                    free_one_ = appendChunk(free_one_, chunk + i);
                }
                chunk->setFirst();
            }
            used_one_ = appendChunk(used_one_, chunk);
        }
        return new(&(chunk->data)) Tobj(args...);
    }

    void free(Tobj *obj) {
        if (!obj) {
            return;
        }
        obj->~Tobj();
        {
            auto chunk = container_of(obj, Chunk, data);
            std::lock_guard<std::mutex> lock(mtx_);
#if NCL_DEBUG
            free_num_++;
#endif
            used_one_ = removeChunk(used_one_, chunk);
            free_one_ = appendChunk(free_one_, chunk);
        }
    }

#if NCL_DEBUG
    string statistics() {
        int64_t used_count = 0, free_count = 0;
        {
            std::lock_guard<std::mutex> lock(mtx_);
            auto p = used_one_;
            while (p) {
                used_count++;
                p = p->next;
            }
            p = free_one_;
            while (p) {
                free_count++;
                p = p->next;
            }
        }
        std::ostringstream oss;
        oss << "obj size: " << sizeof(Tobj) << "\n";
        oss << "pool size: " << used_count + free_count << "\n";
        oss << "free pool size: " << free_count << "\n";
        oss << "malloc count: " << alloc_num_ << "\n";
        oss << "free count: " << free_num_ << "\n";
        return oss.str();
    }
#endif

private:
    struct Chunk {
        unsigned long __prev_mark;
        Chunk *next;
        Tobj data;

        bool isFirst() const {
            return __prev_mark & 1;
        }
        void setFirst() {
            __prev_mark |= 1;
        }
        Chunk *getPrev() {
            return (Chunk *)(__prev_mark & (~(unsigned long)1));
        }
        void setPrev(const Chunk *p) {
            __prev_mark = (unsigned long)p | isFirst();
        }
    };

    Chunk *appendChunk(Chunk *head, Chunk *chunk) {
        chunk->setPrev(nullptr);
        chunk->next = head;
        if (head) {
            head->setPrev(chunk);
        }
        return chunk;
    }

    Chunk *removeChunk(Chunk *head, Chunk *chunk) {
        auto wrap_prev = chunk->getPrev();
        if (chunk == head) {
            head = chunk->next;
            if (head) {
                head->setPrev(nullptr);
            }
        } else {
            wrap_prev->next = chunk->next;
        }
        if (chunk->next) {
            chunk->next->setPrev(wrap_prev);
        }
        return head;
    }

private:
    Chunk *used_one_;
    Chunk *free_one_;
    std::mutex mtx_;

#if NCL_DEBUG
    int64_t alloc_num_{0};
    int64_t free_num_{0};
#endif // NCL_DEBUG
}; // ObjectPool

} // cps
