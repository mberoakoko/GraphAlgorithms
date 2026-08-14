//
// Created by mbero-akoko on 8/12/26.
//

module;
#include <cassert>
#include <cstdint>
#include <cstddef>
#include <vector>
#include <iostream>
#include <numeric>
#include <ranges>
#include <source_location>

export module graph;

export
template<typename  T>
auto add_two(T a, T b) -> T{ return  a + b ; }

// template<typename EdgeType>
// struct EdgeConcept {
//       // Basic placeholder or actual constraints for your Edge struct/class
// };


template<typename It>
concept GraphAdjIterator = requires(It it) {
    { it.beg() } -> std::same_as<int>;
    { it.nxt() } -> std::same_as<int>;
    { it.end() } -> std::same_as<bool>;
};

// 2. Clean, modular Graph concept
template<typename G, typename Edge>
concept GraphConcept = requires(G g, const G cg, Edge e, int v, int w) {
    // Nested iterator requirement
    typename G::adjIterator;
    requires GraphAdjIterator<typename G::adjIterator>;

    // Const inspection
    { cg.vertices() } -> std::same_as<std::uint64_t>;
    { cg.edges() }    -> std::same_as<std::uint64_t>;
    { cg.directed() } -> std::same_as<bool>;

    // Non-const operations
    { g.insert(e) }   -> std::same_as<std::uint64_t>;
    { g.remove(e) }   -> std::same_as<std::uint64_t>;
    { g.edge(v, w) }  -> std::same_as<bool>;

    // Explicit constructor requirement check
    (typename G::adjIterator{cg, v});
};

namespace graph_base {
    template<typename Vertices_t, typename Edges_t>
    class IGraph {

    protected:
        ~IGraph() = default;
    public:

        virtual auto vertex_count() -> std::size_t = 0;
        virtual auto edge_count() -> std::size_t = 0;

        virtual auto add_vertex(const Vertices_t& vertex) -> std::size_t = 0;
        virtual auto add_edge(const Edges_t& edge) -> void = 0;
        virtual auto add_edge_by_index(std::size_t u, std::size_t v) -> void = 0;
        virtual auto add_edge_by_vertices(const Vertices_t& first, const Vertices_t& second ) -> void = 0;

        virtual auto vertex_at_index(std::size_t index) -> Vertices_t = 0;
        virtual auto index_of_vertex(const Vertices_t& vertex) -> std::size_t = 0;


        virtual auto neighbours_for_index(std::size_t index) -> std::vector<Vertices_t> = 0;
        virtual auto neignbours_for_vertex(const Vertices_t& vertex) -> std::vector<Vertices_t> = 0;

        virtual auto edges_for_index(std::size_t index) -> std::vector<Edges_t> = 0;
        virtual auto edges_for_vertex(const Vertices_t& vertices) -> std::vector<Edges_t> = 0;
    };
}

namespace graph_utils {
    template<typename Range, typename T>
    auto get_index(const Range& container, const T& value) -> std::optional<std::size_t> {
        auto it = std::ranges::find(container, value);
        if (it != container.end()) {
            return std::distance(container.begin(), it);
        } else {
            return std::nullopt;
        }
    }

    template <typename T>
    T expect(std::optional<T>&& opt, const std::string_view msg,
                    const std::source_location loc = std::source_location::current()) {
        if (!opt) {
            std::cerr << "Fatal Optional Error: " << msg << "\n"
                      << " At: " << loc.file_name() << ":" << loc.line() << "\n";
            throw std::runtime_error(std::string(msg));
        }
        return *std::move(opt);
    }

}


export namespace graph {
    using vertex_t = std::uint64_t;

    struct Edge {
        vertex_t u { static_cast<vertex_t>(-1) };
        vertex_t v { static_cast<vertex_t>(-1) };

        [[nodiscard]]
        auto reversed() const -> Edge {
            return Edge{.u = v, .v = u};
        }
    };





    template<typename Vertices_t, typename Edges_t = Edge>
    class AdjacencyListGraph : public graph_base::IGraph<Vertices_t, Edges_t> {
        std::vector<Vertices_t> vertices_;
        std::vector<std::vector<Edges_t>> edges_;
    public:
        ~AdjacencyListGraph() = default;

        explicit AdjacencyListGraph(const std::vector<Vertices_t>& vertices)
                :   vertices_(vertices),
                    edges_(vertices.size()) {
        }

        auto vertex_count()  ->  std::size_t   override {
            return vertices_.size();;
        }

        auto edge_count() -> std::size_t override {
            auto sizes = edges_ | std::ranges::views::transform(&std::vector<Edges_t>::size);
            return std::accumulate(std::begin(sizes), std::end(sizes), 0LL);
        };

        auto add_vertex(const Vertices_t &vertex) -> std::size_t override {
            vertices_.emplace_back(vertex);
            edges_.emplace_back(std::vector<Edges_t>{});
            return vertices_.size() - 1;
        }

        auto add_edge(const Edges_t &edge) -> void override {
            edges_.at(edge.v).emplace_back(edge);
            edges_.at(edge.u).emplace_back(edge.reversed());
        };

        auto add_edge_by_index(std::size_t u, std::size_t v) -> void override {
            auto edge = Edges_t{u, v};
            add_edge(edge);
        }

        auto add_edge_by_vertices(const Vertices_t &first, const Vertices_t &second) -> void override {
            const auto  u_opt_idx = graph_utils::get_index(vertices_, first);;
            const auto v_opt_idx = graph_utils::get_index(vertices_, second);

            assert(u_opt_idx.has_value() && "Vertex not found in graph");
            assert(v_opt_idx.has_value() && "Vertex not found in graph");


            add_edge_by_index(*u_opt_idx, *v_opt_idx);
        }

        auto vertex_at_index(std::size_t index) -> Vertices_t override {
            return vertices_.at(index);
        }

        auto index_of_vertex(const Vertices_t &vertex) -> std::size_t override {
            return graph_utils::get_index(vertices_, vertex)
                                .value_or(0);;
        }

        auto neighbours_for_index(std::size_t index) -> std::vector<Vertices_t> override {
            const auto this_vertex_at_index = [this](const std::size_t index_) ->Vertices_t {
                return vertex_at_index(index_);
            };

            const auto neighbours_range = edges_.at(index)
            | std::views::transform(&Edges_t::v)
            | std::views::transform(this_vertex_at_index);
            return std::vector(std::begin(neighbours_range), std::end(neighbours_range));
        }

        auto neignbours_for_vertex(const Vertices_t &vertex) -> std::vector<Vertices_t> override {
            const auto idx = graph_utils::get_index(vertices_, vertex).value();
            return neighbours_for_index(idx);;

        };

        auto edges_for_index(std::size_t index) -> std::vector<Edges_t> override {
            return edges_.at(index);
        }

        auto edges_for_vertex(const Vertices_t &vertices) -> std::vector<Edges_t> override {
            return edges_for_index(graph_utils::get_index(vertices_, vertices).value());
        };
    };




}

export namespace experiments {
    /**
     * This function is purely to experiment on the functionality of the graph structure.
     */
    inline auto initialize_and_iterate() -> void {
        std::vector<std::string> vertices{"Seattle", "San Francisco", "Los Angeles", "Riverside", "Phoenix", "Chicago", "Boston", "New York","Atlanta", "Miami", "Dallas", "Houston", "Detroit", "Philadelphia","Washington"};
        auto city_graphs = graph::AdjacencyListGraph<std::string>{vertices};

        city_graphs.add_edge_by_vertices("Seattle", "Chicago");
        city_graphs.add_edge_by_vertices("Seattle", "San Francisco");
        // city_graphs.add_edge_by_vertices("San Francisco", "Riverside");
        // city_graphs.add_edge_by_vertices("San Francisco", "Los Angeles");
        // city_graphs.add_edge_by_vertices("Los Angeles", "Riverside");
        // city_graphs.add_edge_by_vertices("Los Angeles", "Phoenix");
        // city_graphs.add_edge_by_vertices("Riverside", "Phoenix");
        // city_graphs.add_edge_by_vertices("Riverside", "Chicago");
        // city_graphs.add_edge_by_vertices("Phoenix", "Dallas");
        // city_graphs.add_edge_by_vertices("Phoenix", "Houston");
        // city_graphs.add_edge_by_vertices("Dallas", "Chicago");
        // city_graphs.add_edge_by_vertices("Dallas", "Atlanta");
        // city_graphs.add_edge_by_vertices("Dallas", "Houston");
        // city_graphs.add_edge_by_vertices("Houston", "Atlanta");
        // city_graphs.add_edge_by_vertices("Houston", "Miami");
        // city_graphs.add_edge_by_vertices("Atlanta", "Chicago");
        // city_graphs.add_edge_by_vertices("Atlanta", "Washington");
        // city_graphs.add_edge_by_vertices("Atlanta", "Miami");
        // city_graphs.add_edge_by_vertices("Miami", "Washington");
        // city_graphs.add_edge_by_vertices("Chicago", "Detroit");
        // city_graphs.add_edge_by_vertices("Detroit", "Boston");
        // city_graphs.add_edge_by_vertices("Detroit", "Washington");
        // city_graphs.add_edge_by_vertices("Detroit", "New York");
        // city_graphs.add_edge_by_vertices("Boston", "New York");
        // city_graphs.add_edge_by_vertices("New York", "Philadelphia");
        // city_graphs.add_edge_by_vertices("Philadelphia", "Washington");
        std::cout<< "Edge count :=" << city_graphs.edge_count() << "\n";
    }



}
