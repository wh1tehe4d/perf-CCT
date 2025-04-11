#include <vector>
#include <string>
#include <memory>
#include <map>

#ifndef CCT_HELPER_H
#define CCT_HELPER_H

class CCT;

bool is_sorted(std::vector< std::pair< std::vector< std::string >, long long > >&);


CCT CCT_build_tree(std::vector< std::pair< std::vector< std::string >, long long > >&);

#endif


#ifndef CCT_NODE_H
#define CCT_NODE_H

class CCT;

class CCT_iter;

class CCT_node {
    
    friend CCT;

    friend CCT_iter;

    std::map< std::string, std::unique_ptr< CCT_node > > children;
    
    CCT_node* parent;

    long long data;

public:

    CCT_node(long long, CCT_node*);

    CCT_node(CCT_node*);

};

#endif // CCT_node class


#ifndef CCT_H
#define CCT_H

class CCT {

    using record = std::pair< std::vector< std::string >, long long >;

    std::unique_ptr< CCT_node > root;

    void construct_sorted(std::vector< record >&);

    void construct_default(std::vector< record >&);

public:

    CCT();

    CCT(std::vector< record >&, bool);

    void insert(record&);

    bool empty() const;

    CCT_iter begin();

    CCT_iter end();


};

#endif // CCT class


#ifndef CCT_ITER_H
#define CCT_ITER_H

class CCT_iter {

    friend CCT;

    CCT_node* curr;

    using stack_elem = std::tuple< CCT_node*, bool, std::map< std::string, std::unique_ptr< CCT_node > >::iterator >;

    std::vector< stack_elem > stack;

    std::vector< std::string > context;

    CCT_iter(CCT_node*);

    CCT_iter(CCT_node*, std::vector< std::string >&);

public:

    CCT_iter& operator++();

    friend bool operator==(const CCT_iter&, const CCT_iter&);

    friend bool operator!=(const CCT_iter& left, const CCT_iter& right);

    std::pair< std::vector< std::string >, long long > operator*();

};

#endif