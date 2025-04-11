#include "cct.h"
#include <cassert>
#include <tuple>

using record = std::pair< std::vector< std::string >, long long >;

// helper
bool is_sorted(std::vector< record >& records) {
    std::size_t size = records.size();
    for (std::size_t i = 1; i < size; ++i) {
        if (records[i].first < records[i - 1].first)
            return false;
    }

    return true;
}

CCT CCT_build_tree(std::vector< record >& records) {
    if (is_sorted(records))
        return CCT(records, true);
    else
        return CCT(records, false);
}

// CCT_node
CCT_node::CCT_node(long long d, CCT_node* p) {
    data = d;
    parent = p;
}

CCT_node::CCT_node(CCT_node* p) : CCT_node(-1, p) {}


// CCT
CCT::CCT() {
    root = std::make_unique< CCT_node >(-1, nullptr);
}

CCT::CCT(std::vector< record >& records, bool sorted = false) : CCT() {
    if (sorted) {
        construct_sorted(records);
    } else 
        construct_default(records);
}

void CCT::construct_sorted(std::vector< record >& records) {
    std::vector< std::string > self = {};
    CCT_node* curr = root.get();
    std::size_t depth = 0;

    for (record& rec : records) {
        std::size_t size = rec.first.size();
        std::size_t i;
        // we find the length of our longest common prefix
        for (i = 0; i < std::min(depth, size) && self[i] == rec.first[i]; ++i);

        // we go up in the tree to our lowest common ancestor
        for (; depth > i; --depth) 
            curr = curr->parent;

        // we add the rest of the context
        for (depth = i; depth < size; ++depth)
            // emplace could theoretically fail, but here there is not much we can do, we would have to implement transaction-like insertion,
            // i.e. insert all or insert nothing
            curr = curr->children.emplace( rec.first[depth], std::make_unique< CCT_node >(curr) ).first->second.get();
        
        curr->data = rec.second;
        self = rec.first;
    }
}

void CCT::construct_default(std::vector< record >& records) {
    for (auto record : records)
        insert(record);

}

void CCT::insert(record& rec) {
    if (rec.first.empty()) return;

    auto curr = root.get();
    std::size_t size = rec.first.size();
    for (std::size_t i = 0; i < size; ++i) {
        if (auto next = curr->children.find(rec.first[i]); next != curr->children.end()) {
            curr = next->second.get();
        } else {
            // same here
            curr = curr->children.emplace( rec.first[i], std::make_unique< CCT_node >(curr)  ).first->second.get();
        }
    }

    curr->data = rec.second;
}

bool CCT::empty() const {
    return root == nullptr;
}

CCT_iter CCT::begin() {
    return CCT_iter(root.get());
}

CCT_iter CCT::end() {
    return CCT_iter(nullptr);
}


// CCT_iter
CCT_iter::CCT_iter(CCT_node* c) {
    if (c != nullptr) {
        stack.emplace_back(c, true, c->children.begin());
        operator++();
    }
}

CCT_iter& CCT_iter::operator++() {
    while (!stack.empty()) {
        CCT_node* curr = std::get<0>(stack.back());
        bool used = std::get<1>(stack.back());
        std::map< std::string, std::unique_ptr< CCT_node > >::iterator children_iter = std::get<2>(stack.back());


        if (curr->data == -1 || used) {
            
            if (children_iter != curr->children.end()) {
                stack_elem new_elem = {children_iter->second.get(), false, children_iter->second.get()->children.begin()};
                ++std::get<2>(stack.back());
                stack.push_back(new_elem);
                context.push_back(children_iter->first);
            } else {
                if (curr->parent != nullptr) context.pop_back();
                stack.pop_back();
            }

        } else {
            std::get<1>(stack.back()) = true;
            break;
        }

    }

    return *this;
}

bool operator==(const CCT_iter& left, const CCT_iter& right) {
    return left.stack == right.stack;
}

bool operator!=(const CCT_iter& left, const CCT_iter& right) {
    return !(left == right);
}

std::pair< std::vector< std::string >, long long > CCT_iter::operator*() {
    auto [curr, _, __] = stack.back();
    
    return { context, curr->data };
}