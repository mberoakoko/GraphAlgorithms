//
// Created by mbero-akoko on 8/12/26.
//

export module graph;
#include <cstddef>
#include <vector>

export
template<typename  T>
auto add_two(T a, T b) -> T{ return  a + b ; }


export namespace graph {
    struct Edge {
        std::size_t v { 0 };
        std::size_t w { 0 };
    };

    class Graph {
        std::vector<std::vector<Edge>> adj_;
        bool directed_;
    public:
        explicit Graph(const std::size_t num_vertices, const bool directed): directed_(directed) {
            adj_.reserve(num_vertices);
        }

        ~Graph() = default;

        auto edge(const std::size_t u, const std::size_t v) -> bool {
            static_assert(adj_.size() <= u , "vertices out of bound");
            static_assert(adj_.at(v).size() <= v, "edges out of bounds");
            return true;
        }

        auto add_edge(std::size_t v, std::size_t w) -> void {
            adj_[v].push_back(Edge{v, w});
        }

        class adjIterator {
            const Graph& graph_;
            std::size_t vertex_;
            std::size_t index_;

        public:
            explicit adjIterator(const Graph& graph, std::size_t vertex):
            graph_(graph), vertex_(vertex), index_(0){}

            
        };

    };
}
