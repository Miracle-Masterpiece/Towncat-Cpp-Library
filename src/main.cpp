#include <tc/string.hpp>
#include <iostream>


#include <tc/inline_linear_allocator.hpp>
#include <tc/array_list.hpp>
#include <tc/array.hpp>
#include <tc/free_list_allocator.hpp>
#include <tc/linked_list.hpp>

bool enable_throw = false;

struct test {
    tc::string s;
    test() = default;
    test(const char* str) : s(str) {};
    test(test&& t) : s(std::move(t.s)){
        if (enable_throw && s.equals("throw"))
        {
            throw tc::make_except<tc::runtime_exception>("exception");
        }
    }
    ~test() {
        std::cout << "dtor " << s.c_str() << " \n"; 
    }
    test(const test&) = delete;
    test& operator= (const test&) = delete;
};

#include <tc/hash_map.hpp>

int main() {
    tca::free_list_allocator alloc0;
    tca::free_list_allocator alloc1;
    try {
        tc::linked_list<test> tmp(&alloc0);
        tc::linked_list<test> list(&alloc1);
        
        tmp.add(test("1"));
        tmp.add(test("2"));
        tmp.add(test("3"));
        tmp.add(test("throw"));
        tmp.add(test("4"));
        tmp.add(test("5"));
        tmp.add(test("6"));

        enable_throw = true;
        list = std::move(tmp);

        // for (test& t : list)
        // {
        //     std::cout << t.s.c_str() << "\n";
        // }

    } catch (const tc::throwable& e) {
        std::cout << e.cause() << "\n";
    }
    alloc0.print_log();
    alloc1.print_log();
}