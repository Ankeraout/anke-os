#ifndef __INCLUDE_UTIL_TREE_HPP__
#define __INCLUDE_UTIL_TREE_HPP__

#include "util/list.hpp"

namespace kernel {
namespace util {
template<typename T>
struct TreeNode {
    TreeNode<T> *m_parent;
    LinkedList<TreeNode<T>> m_children;
    T m_data;
};
}
}

#endif
