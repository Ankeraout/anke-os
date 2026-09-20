#ifndef __INCLUDE_UTIL_LIST_HPP__
#define __INCLUDE_UTIL_LIST_HPP__

#include <cstddef>
#include <cstdint>

namespace kernel {
namespace util {
template<typename T>
struct LinkedListNode {
    T m_data;
    LinkedListNode<T> *m_previous;
    LinkedListNode<T> *m_next;
};

template<typename T>
class LinkedList {
public:
    LinkedList() :
    m_first(nullptr),
    m_last(nullptr),
    m_length(0)
    {

    }

    ~LinkedList() {
        LinkedListNode<T> *l_node = this->m_first;

        while(l_node != nullptr) {
            LinkedListNode<T> *l_nextNode(l_node->m_next);
            delete l_node;
            l_node = l_nextNode;
        }
    }

    void add(T p_data) {
        this->insert(this->m_length, p_data);
    }

    void addNode(LinkedListNode<T> *p_node) {
        this->insertNode(this->m_length, p_node);
    }

    LinkedListNode<T> *find(T p_data) {
        LinkedListNode<T> *l_node = this->m_first;

        while((l_node != nullptr) && (l_node->m_data != p_data)) {
            l_node = l_node->m_next;
        }

        return l_node;
    }

    LinkedListNode<T> *get(size_t p_index) {
        if(p_index >= this->m_length) {
            return nullptr;
        }

        LinkedListNode<T> *l_node = this->m_first;
        size_t l_index = 0;
        
        while(l_index < p_index) {
            l_node = l_node->m_next;
            l_index++;
        }

        return l_node;
    }

    LinkedListNode<T> *getFirst() {
        return this->m_first;
    }

    LinkedListNode<T> *getLast() {
        return this->m_last;
    }

    std::size_t getLength() {
        return this->m_length;
    }

    bool insert(size_t p_index, T p_data) {
        if(p_index > this->m_length) {
            return false;
        }
        
        LinkedListNode<T> *l_newNode = new LinkedListNode<T>;
        l_newNode->m_data = p_data;

        if(!this->insertNode(p_index, p_data)) {
            delete l_newNode;
            return false;
        }

        return true;
    }

    bool insertNode(size_t p_index, LinkedListNode<T> *p_node) {
        if(p_index > this->m_length) {
            return false;
        } else if(p_index == 0) {
            if(this->m_length == 0) {
                this->m_last = p_node;
            } else {
                this->m_first->m_previous = p_node;
            }

            p_node->m_previous = nullptr;
            p_node->m_next = this->m_first;
            this->m_first = p_node;
        } else if(p_index == this->m_length) {
            if(this->m_length == 0) {
                this->m_first = p_node;
            } else {
                this->m_last->m_next = p_node;
            }

            p_node->m_previous = this->m_last;
            p_node->m_next = nullptr;
            this->m_last = p_node;
        } else {
            LinkedListNode<T> *l_nextNode = this->get(p_index);

            p_node->m_next = l_nextNode;
            p_node->m_previous = l_nextNode->m_previous;
            l_nextNode->m_previous->m_next = p_node;
            l_nextNode->m_previous = p_node;
        }

        this->m_length++;

        return true;
    }

    void insertNodeBefore(
        LinkedListNode<T> *p_node,
        LinkedListNode<T> *p_newNode
    ) {
        if(p_node->m_previous == nullptr) {
            this->m_first = p_newNode;
        } else {
            p_node->m_previous->m_next = p_newNode;
        }

        p_newNode->m_previous = p_node->m_previous;
        p_newNode->m_next = p_node;
        p_node->m_previous = p_newNode;
    }

    void remap(void *p_oldBase, void *p_newBase) {
        std::uintptr_t l_oldBase = reinterpret_cast<std::uintptr_t>(p_oldBase);
        std::uintptr_t l_newBase = reinterpret_cast<std::uintptr_t>(p_newBase);
        std::ptrdiff_t l_offset = l_newBase - l_oldBase;

        if(this->m_first != nullptr) {
            LinkedList::remapPointer(this->m_first, l_offset);
        }

        if(this->m_last != nullptr) {
            LinkedList::remapPointer(this->m_last, l_offset);
        }

        LinkedListNode<T> *l_node = this->m_first;

        while(l_node != nullptr) {
            if(l_node->m_previous != nullptr) {
                LinkedList::remapPointer(l_node->m_previous, l_offset);
            }

            LinkedList::remapPointer(l_node->m_next, l_offset);
            l_node = l_node->m_next;
        }
    }

    bool remove(T p_data) {
        LinkedListNode<T> *l_node = this->find(p_data);

        if(l_node == nullptr) {
            return false;
        }

        this->removeNode(l_node);

        return true;
    }

    bool removeAt(size_t p_index) {
        LinkedListNode<T> *l_node = this->get(p_index);

        if(l_node == nullptr) {
            return false;
        }

        this->removeNode(l_node);

        return true;
    }

    void removeNode(LinkedListNode<T> *p_node, bool p_delete = true) {
        if(p_node == this->m_first) {
            this->m_first = p_node->m_next;
        } else {
            p_node->m_previous->m_next = p_node->m_next;
        }

        if(p_node == this->m_last) {
            this->m_last = p_node->m_previous;
        } else {
            p_node->m_next->m_previous = p_node->m_previous;
        }

        this->m_length--;

        if(p_delete) {
            delete p_node;
        }
    }

private:
    LinkedListNode<T> *m_first;
    LinkedListNode<T> *m_last;
    std::size_t m_length;

    static void remapPointer(
        LinkedListNode<T> *&p_node,
        std::ptrdiff_t p_offset
    ) {
        p_node = reinterpret_cast<LinkedListNode<T> *>(
            reinterpret_cast<std::uintptr_t>(p_node) + p_offset
        );
    }
};
}
}

#endif
