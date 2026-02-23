#include <iostream>

/*

operator:
+ - * / %
** :: ,
= += -= /= *= %=
== != > < >= <=
&& ||
& | ^ ~
-> . [] () {}

keywords:

while for return class struct template requires concepts
if else switch case default break continue match using namespace public private
protected const contract delete new this true false null
modules export import

export modules ModuleName;

import std.io;

using std::println;

namespace detail {

}

fn function_name( (parameters) ) (-> return_type) {
}
type identifier = expression;

struct StructName {
    field1: type,
    field2: type,
}
// struct 只能存储数据成员

template <typename T> requires std::invocable<T, void>
class ClassName {

    fn method() -> T;
private:
    field: type;
    // 初始化统一放于构造函数内部
public:
    constructor(T param) : OtherClass(param) {
        field = param;
    }
    constructor(T param) : default;
    constructor(T param) : delete;
    destructor() : default;
}
// 没有继承,只有组合
// 强制转换必须为显式,无隐式转换
// 指针使用被限制

// 关键字全为小写
*/
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>
class KeywordTrieTree {
public:
    struct Node {
        char trie;
        std::vector< Node > nodes;
        explicit Node( char _trie ) {
            this->trie = _trie;
        }
    };

    auto insert( std::string_view keyword ) -> void {
        ( []( this auto &&self, std::string_view keyword, Node &theads ) {
            if ( keyword.size( ) == 1 ) {
                return;
                // 最后一个字
            }

            auto trie = keyword[ 0 ];
            for ( auto &nnode : theads.nodes ) {
                if ( nnode.trie == trie ) {
                    // 存在, 直接递归
                    self( keyword.substr( 1 ), nnode );
                    return;
                }
            }
            // 都不存在,创建,递归
            theads.nodes.emplace_back( Node { trie } );
            self( keyword.substr( 1 ), theads.nodes.back( ) );
        } )( keyword.substr( 1 ), this->heads[ keyword[ 0 ] - 'a' ] );
    }

    auto match( std::string_view word ) {
        return ( []( this auto &&self, std::string_view word, Node &theads ) -> bool {
            if ( word.size( ) == 1 && theads.nodes.empty( ) /*特殊化,一般字典树无需第二个判断条件*/ ) {
                return true;
            }
            auto trie = word[ 0 ];
            for ( auto &nnode : theads.nodes ) {
                if ( nnode.trie == trie ) {
                    return self( word.substr( 1 ), nnode );
                }
            }
            return false;
        } )( word.substr( 1 ), this->heads[ word[ 0 ] - 'a' ] );
    }

    KeywordTrieTree( ) {
        for ( auto trie : std::ranges::views::iota( 'a', 'z' + 1 ) ) {
            this->heads.emplace_back( Node { trie } );
        }

        constexpr std::string_view keyword_table[] {
            "type",
            "fn",
            "while",
            "for",
            "return",
            "class",
            "struct",
            "template",
            "requires",
            "concepts",
            "if",
            "else",
            "switch",
            "case",
            "default",
            "break",
            "continue",
            "match",
            "using",
            "namespace",
            "public",
            "private",
            "const",
            "contract",
            "delete",
            "new",
            "true",
            "false",
            "null",
            "modules",
            "export",
            "import"
        };

        for ( auto s : keyword_table ) {
            this->insert( s );
        }

        // 建树
    }

    ~KeywordTrieTree( ) = default;

private:
    std::vector< Node > heads { };
};
KeywordTrieTree keywords;
#include <filesystem>
#include <fstream>
int main( int argc, char **argv ) {
    // 打表
    std::println( "{}", keywords.match( "expor" ) );

    std::string text {
        "import std;\n"
        "export modules Main;\n"
        "fn main(): int { std::println(\"hello world\"); }"
    };

    return 0;
}
