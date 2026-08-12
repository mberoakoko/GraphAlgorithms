//
// Created by mbero-akoko on 8/12/26.
//

module;
#include <cstdint>
#include <cstddef>
#include <vector>
#include <iostream>

export module graph;

export
template<typename  T>
auto add_two(T a, T b) -> T{ return  a + b ; }


export namespace graph {
    using vertex_t = std::uint64_t;

    struct Edge {
        vertex_t v { static_cast<vertex_t>(-1) };
        vertex_t w { static_cast<vertex_t>(-1) };
    };

    class Graph {
        std::vector<std::vector<Edge>> adj_;
        bool directed_;
    public:
        explicit Graph(const std::size_t num_vertices, const bool directed): directed_(directed) {
            adj_.resize(num_vertices);
            for (auto & index : adj_) {
                index = {};
            }
        }

        ~Graph() = default;

        // auto edge(const std::size_t u, const std::size_t v) -> bool {
        //     // static_assert(adj_.size() <= u , "vertices out of bound");
        //     // static_assert(adj_.at(v).size() <= v, "edges out of bounds");
        //     return true;
        // }

        auto add_edge(vertex_t v, vertex_t w) -> void {
            adj_[v].push_back(Edge{v, w});
            if ( not directed_) {
                adj_[w].push_back(Edge(w, v));
            }
        }

        class adjIterator {
            const Graph& graph_;
            vertex_t vertex_;
            std::size_t index_;

        public:
            explicit adjIterator(const Graph& graph, std::size_t vertex):
            graph_(graph), vertex_(vertex), index_(0){}

            static constexpr vertex_t null_vertex = -1;

            auto beg() -> vertex_t {
                index_ = 0;
                return (index_ < graph_.adj_.at(vertex_).size()) ? graph_.adj_.at(vertex_).at(index_).w : null_vertex;
            }

            auto next() -> vertex_t {
                index_ ++;
                return (index_ < graph_.adj_.at(vertex_).size()) ? graph_.adj_.at(vertex_).at(index_).w : null_vertex;
            }

            auto end() -> bool {
                return index_ >= graph_.adj_.at(vertex_).size();
            }

        };

    };
}

export namespace experiments {
    /**
     * This function is purely to experiment on the functionality of the graph structure.
     */
    inline auto initialize_and_iterate() -> void {
        auto test_graph = graph::Graph(10, true);
        test_graph.add_edge(0, 0);
        test_graph.add_edge(0, 1);
        test_graph.add_edge(0, 3);

        const graph::vertex_t v = 0;
        std::cout << "Iterating using the iterator \n";
        graph::Graph::adjIterator iter(test_graph, v);

        for (auto it = iter.beg(); not iter.end() ; it = iter.next()) {
            std::cout << v  << " -> " << "w " << it << "\n";
        }


    }



}
