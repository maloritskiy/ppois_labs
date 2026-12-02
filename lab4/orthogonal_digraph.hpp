#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <list>
#include <ostream>
#include <stdexcept>
#include <utility>
#include <vector>

#include "orthogonal_digraph_iterators.hpp"

namespace lab4 {

template <typename T>
class OrthogonalDigraph
{
private:
    using Vertex = detail::DigraphVertex<T>;
    using Edge = detail::DigraphEdge<T>;

    std::list<Vertex> vertices_;
    std::list<Edge> edges_;

public:
    using value_type = T;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using edge_value_type = std::pair<T, T>;

    using EdgeReference = detail::DigraphEdgeReference<T>;
    using EdgeArrowProxy = detail::DigraphEdgeArrowProxy<T>;

    template <bool IsConst>
    using BasicVertexIterator = detail::DigraphVertexIterator<T, IsConst>;

    template <bool IsConst>
    using BasicEdgeIterator = detail::DigraphEdgeIterator<T, IsConst>;

    template <bool IsConst>
    using BasicIncidentEdgeIterator = detail::DigraphIncidentEdgeIterator<T, IsConst>;

    template <bool IsConst>
    using BasicAdjacentVertexIterator = detail::DigraphAdjacentVertexIterator<T, IsConst>;

    using vertex_iterator = BasicVertexIterator<false>;
    using const_vertex_iterator = BasicVertexIterator<true>;
    using vertex_reverse_iterator = std::reverse_iterator<vertex_iterator>;
    using const_vertex_reverse_iterator = std::reverse_iterator<const_vertex_iterator>;

    using edge_iterator = BasicEdgeIterator<false>;
    using const_edge_iterator = BasicEdgeIterator<true>;
    using edge_reverse_iterator = std::reverse_iterator<edge_iterator>;
    using const_edge_reverse_iterator = std::reverse_iterator<const_edge_iterator>;

    using incident_edge_iterator = BasicIncidentEdgeIterator<false>;
    using const_incident_edge_iterator = BasicIncidentEdgeIterator<true>;
    using incident_edge_reverse_iterator = std::reverse_iterator<incident_edge_iterator>;
    using const_incident_edge_reverse_iterator = std::reverse_iterator<const_incident_edge_iterator>;

    using adjacent_vertex_iterator = BasicAdjacentVertexIterator<false>;
    using const_adjacent_vertex_iterator = BasicAdjacentVertexIterator<true>;
    using adjacent_vertex_reverse_iterator = std::reverse_iterator<adjacent_vertex_iterator>;
    using const_adjacent_vertex_reverse_iterator = std::reverse_iterator<const_adjacent_vertex_iterator>;

    // Основные итераторы контейнера перебирают вершины.
    using iterator = vertex_iterator;
    using const_iterator = const_vertex_iterator;
    using reverse_iterator = vertex_reverse_iterator;
    using const_reverse_iterator = const_vertex_reverse_iterator;

    OrthogonalDigraph() = default;

    // Глубокое копирование: сначала создаются вершины, затем рёбра между копиями вершин.
    OrthogonalDigraph(const OrthogonalDigraph& other)
    {
        for (const Vertex& vertex : other.vertices_) {
            addVertex(vertex.value);
        }

        for (const Edge& edge : other.edges_) {
            addEdge(edge.from->value, edge.to->value);
        }
    }

    OrthogonalDigraph& operator=(const OrthogonalDigraph& other)
    {
        if (this != &other) {
            OrthogonalDigraph copy(other);
            swap(copy);
        }
        return *this;
    }

    ~OrthogonalDigraph() = default;

    void swap(OrthogonalDigraph& other) noexcept
    {
        vertices_.swap(other.vertices_);
        edges_.swap(other.edges_);
    }

    bool empty() const noexcept
    {
        return vertices_.empty();
    }

    size_type size() const noexcept
    {
        return vertices_.size();
    }

    size_type vertexCount() const noexcept
    {
        return vertices_.size();
    }

    size_type edgeCount() const noexcept
    {
        return edges_.size();
    }

    void clear() noexcept
    {
        edges_.clear();
        vertices_.clear();
    }

    bool hasVertex(const T& value) const
    {
        return findVertex(value) != vertices_.cend();
    }

    bool hasEdge(const T& from, const T& to) const
    {
        const Vertex* source = findVertexNode(from);
        const Vertex* destination = findVertexNode(to);
        if (source == nullptr || destination == nullptr) {
            return false;
        }

        for (const Edge* edge = source->firstOutgoing; edge != nullptr; edge = edge->nextOutgoing) {
            if (edge->to == destination) {
                return true;
            }
        }
        return false;
    }

    size_type inDegree(const T& value) const
    {
        const Vertex* vertex = requireVertex(value);
        size_type result = 0;
        for (const Edge* edge = vertex->firstIncoming; edge != nullptr; edge = edge->nextIncoming) {
            ++result;
        }
        return result;
    }

    size_type outDegree(const T& value) const
    {
        const Vertex* vertex = requireVertex(value);
        size_type result = 0;
        for (const Edge* edge = vertex->firstOutgoing; edge != nullptr; edge = edge->nextOutgoing) {
            ++result;
        }
        return result;
    }

    // Степень вершины ориентированного графа — сумма входящей и исходящей степеней.
    size_type vertexDegree(const T& value) const
    {
        return inDegree(value) + outDegree(value);
    }

    // Принятая здесь трактовка степени ребра: количество других рёбер,
    // имеющих с данным ребром хотя бы одну общую вершину.
    size_type edgeDegree(const T& from, const T& to) const
    {
        const Vertex* source = findVertexNode(from);
        const Vertex* destination = findVertexNode(to);
        if (source == nullptr || destination == nullptr) {
            throw std::out_of_range("Edge endpoints are not present in the graph");
        }

        const Edge* selected = findEdge(source, destination);
        if (selected == nullptr) {
            throw std::out_of_range("The requested edge does not exist");
        }

        size_type result = 0;
        for (const Edge& edge : edges_) {
            if (&edge == selected) {
                continue;
            }

            if (edge.from == source || edge.to == source ||
                edge.from == destination || edge.to == destination) {
                ++result;
            }
        }
        return result;
    }

    vertex_iterator addVertex(const T& value)
    {
        if (hasVertex(value)) {
            throw std::invalid_argument("Vertex already exists");
        }

        vertices_.emplace_back(value);
        auto position = vertices_.end();
        --position;
        return vertex_iterator(this, position);
    }

    edge_iterator addEdge(const T& from, const T& to)
    {
        Vertex* source = findVertexNode(from);
        Vertex* destination = findVertexNode(to);

        if (source == nullptr || destination == nullptr) {
            throw std::out_of_range("Both edge endpoints must exist in the graph");
        }

        if (findEdge(source, destination) != nullptr) {
            throw std::invalid_argument("Edge already exists");
        }

        edges_.emplace_back(source, destination);
        auto position = edges_.end();
        --position;
        Edge* edge = &*position;
        linkEdge(edge);
        return edge_iterator(this, position);
    }

    void removeVertex(const T& value)
    {
        auto position = findVertex(value);
        if (position == vertices_.end()) {
            throw std::out_of_range("Vertex does not exist");
        }
        eraseVertex(iterator(this, position));
    }

    void removeEdge(const T& from, const T& to)
    {
        Vertex* source = findVertexNode(from);
        Vertex* destination = findVertexNode(to);
        if (source == nullptr || destination == nullptr) {
            throw std::out_of_range("Edge endpoints are not present in the graph");
        }

        Edge* edge = findEdge(source, destination);
        if (edge == nullptr) {
            throw std::out_of_range("Edge does not exist");
        }

        eraseEdgePointer(edge);
    }

    iterator eraseVertex(const_iterator position)
    {
        if (position.graph_ != this || position.current_ == vertices_.cend()) {
            throw std::invalid_argument("Invalid vertex iterator");
        }

        Vertex* vertex = const_cast<Vertex*>(&*position.current_);

        while (vertex->firstOutgoing != nullptr) {
            eraseEdgePointer(vertex->firstOutgoing);
        }
        while (vertex->firstIncoming != nullptr) {
            eraseEdgePointer(vertex->firstIncoming);
        }

        auto next = vertices_.erase(position.current_);
        return iterator(this, next);
    }

    iterator eraseVertex(iterator position)
    {
        return eraseVertex(const_iterator(position));
    }

    edge_iterator eraseEdge(const_edge_iterator position)
    {
        if (position.graph_ != this || position.current_ == edges_.cend()) {
            throw std::invalid_argument("Invalid edge iterator");
        }

        Edge* edge = const_cast<Edge*>(&*position.current_);
        unlinkEdge(edge);
        auto next = edges_.erase(position.current_);
        return edge_iterator(this, next);
    }

    edge_iterator eraseEdge(edge_iterator position)
    {
        return eraseEdge(const_edge_iterator(position));
    }

    // Итераторы вершин.
    iterator begin() noexcept { return iterator(this, vertices_.begin()); }
    iterator end() noexcept { return iterator(this, vertices_.end()); }
    const_iterator begin() const noexcept { return cbegin(); }
    const_iterator end() const noexcept { return cend(); }
    const_iterator cbegin() const noexcept { return const_iterator(this, vertices_.cbegin()); }
    const_iterator cend() const noexcept { return const_iterator(this, vertices_.cend()); }

    reverse_iterator rbegin() noexcept { return reverse_iterator(end()); }
    reverse_iterator rend() noexcept { return reverse_iterator(begin()); }
    const_reverse_iterator rbegin() const noexcept { return const_reverse_iterator(end()); }
    const_reverse_iterator rend() const noexcept { return const_reverse_iterator(begin()); }
    const_reverse_iterator crbegin() const noexcept { return const_reverse_iterator(cend()); }
    const_reverse_iterator crend() const noexcept { return const_reverse_iterator(cbegin()); }

    // Итераторы всех рёбер.
    edge_iterator edgesBegin() noexcept { return edge_iterator(this, edges_.begin()); }
    edge_iterator edgesEnd() noexcept { return edge_iterator(this, edges_.end()); }
    const_edge_iterator edgesBegin() const noexcept { return edgesCBegin(); }
    const_edge_iterator edgesEnd() const noexcept { return edgesCEnd(); }
    const_edge_iterator edgesCBegin() const noexcept { return const_edge_iterator(this, edges_.cbegin()); }
    const_edge_iterator edgesCEnd() const noexcept { return const_edge_iterator(this, edges_.cend()); }

    edge_reverse_iterator edgesRBegin() noexcept { return edge_reverse_iterator(edgesEnd()); }
    edge_reverse_iterator edgesREnd() noexcept { return edge_reverse_iterator(edgesBegin()); }
    const_edge_reverse_iterator edgesRBegin() const noexcept { return const_edge_reverse_iterator(edgesEnd()); }
    const_edge_reverse_iterator edgesREnd() const noexcept { return const_edge_reverse_iterator(edgesBegin()); }
    const_edge_reverse_iterator edgesCRBegin() const noexcept { return const_edge_reverse_iterator(edgesCEnd()); }
    const_edge_reverse_iterator edgesCREnd() const noexcept { return const_edge_reverse_iterator(edgesCBegin()); }

    // Итераторы рёбер, инцидентных вершине (сначала входящие, затем исходящие).
    incident_edge_iterator incidentEdgesBegin(const T& value)
    {
        Vertex* vertex = requireVertexMutable(value);
        if (vertex->firstIncoming != nullptr) {
            return incident_edge_iterator(this, vertex, vertex->firstIncoming, false);
        }
        Edge* first = firstNonLoopOutgoing(vertex);
        return incident_edge_iterator(this, vertex, first, true);
    }

    incident_edge_iterator incidentEdgesEnd(const T& value)
    {
        return incident_edge_iterator(this, requireVertexMutable(value), nullptr, true);
    }

    const_incident_edge_iterator incidentEdgesBegin(const T& value) const
    {
        const Vertex* vertex = requireVertex(value);
        if (vertex->firstIncoming != nullptr) {
            return const_incident_edge_iterator(this, vertex, vertex->firstIncoming, false);
        }
        const Edge* first = firstNonLoopOutgoing(vertex);
        return const_incident_edge_iterator(this, vertex, first, true);
    }

    const_incident_edge_iterator incidentEdgesEnd(const T& value) const
    {
        return const_incident_edge_iterator(this, requireVertex(value), nullptr, true);
    }

    const_incident_edge_iterator incidentEdgesCBegin(const T& value) const
    {
        return incidentEdgesBegin(value);
    }

    const_incident_edge_iterator incidentEdgesCEnd(const T& value) const
    {
        return incidentEdgesEnd(value);
    }

    incident_edge_reverse_iterator incidentEdgesRBegin(const T& value)
    {
        return incident_edge_reverse_iterator(incidentEdgesEnd(value));
    }

    incident_edge_reverse_iterator incidentEdgesREnd(const T& value)
    {
        return incident_edge_reverse_iterator(incidentEdgesBegin(value));
    }

    const_incident_edge_reverse_iterator incidentEdgesRBegin(const T& value) const
    {
        return const_incident_edge_reverse_iterator(incidentEdgesEnd(value));
    }

    const_incident_edge_reverse_iterator incidentEdgesREnd(const T& value) const
    {
        return const_incident_edge_reverse_iterator(incidentEdgesBegin(value));
    }

    const_incident_edge_reverse_iterator incidentEdgesCRBegin(const T& value) const
    {
        return const_incident_edge_reverse_iterator(incidentEdgesCEnd(value));
    }

    const_incident_edge_reverse_iterator incidentEdgesCREnd(const T& value) const
    {
        return const_incident_edge_reverse_iterator(incidentEdgesCBegin(value));
    }

    // Смежными считаются конечные вершины исходящих из данной вершины рёбер.
    adjacent_vertex_iterator adjacentVerticesBegin(const T& value)
    {
        Vertex* vertex = requireVertexMutable(value);
        return adjacent_vertex_iterator(this, vertex, vertex->firstOutgoing);
    }

    adjacent_vertex_iterator adjacentVerticesEnd(const T& value)
    {
        return adjacent_vertex_iterator(this, requireVertexMutable(value), nullptr);
    }

    const_adjacent_vertex_iterator adjacentVerticesBegin(const T& value) const
    {
        const Vertex* vertex = requireVertex(value);
        return const_adjacent_vertex_iterator(this, vertex, vertex->firstOutgoing);
    }

    const_adjacent_vertex_iterator adjacentVerticesEnd(const T& value) const
    {
        return const_adjacent_vertex_iterator(this, requireVertex(value), nullptr);
    }

    const_adjacent_vertex_iterator adjacentVerticesCBegin(const T& value) const
    {
        return adjacentVerticesBegin(value);
    }

    const_adjacent_vertex_iterator adjacentVerticesCEnd(const T& value) const
    {
        return adjacentVerticesEnd(value);
    }

    adjacent_vertex_reverse_iterator adjacentVerticesRBegin(const T& value)
    {
        return adjacent_vertex_reverse_iterator(adjacentVerticesEnd(value));
    }

    adjacent_vertex_reverse_iterator adjacentVerticesREnd(const T& value)
    {
        return adjacent_vertex_reverse_iterator(adjacentVerticesBegin(value));
    }

    const_adjacent_vertex_reverse_iterator adjacentVerticesRBegin(const T& value) const
    {
        return const_adjacent_vertex_reverse_iterator(adjacentVerticesEnd(value));
    }

    const_adjacent_vertex_reverse_iterator adjacentVerticesREnd(const T& value) const
    {
        return const_adjacent_vertex_reverse_iterator(adjacentVerticesBegin(value));
    }

    const_adjacent_vertex_reverse_iterator adjacentVerticesCRBegin(const T& value) const
    {
        return const_adjacent_vertex_reverse_iterator(adjacentVerticesCEnd(value));
    }

    const_adjacent_vertex_reverse_iterator adjacentVerticesCREnd(const T& value) const
    {
        return const_adjacent_vertex_reverse_iterator(adjacentVerticesCBegin(value));
    }

    bool operator==(const OrthogonalDigraph& other) const
    {
        if (vertexCount() != other.vertexCount() || edgeCount() != other.edgeCount()) {
            return false;
        }

        for (const Vertex& vertex : vertices_) {
            if (!other.hasVertex(vertex.value)) {
                return false;
            }
        }

        for (const Edge& edge : edges_) {
            if (!other.hasEdge(edge.from->value, edge.to->value)) {
                return false;
            }
        }

        return true;
    }

    bool operator!=(const OrthogonalDigraph& other) const
    {
        return !(*this == other);
    }

    bool operator<(const OrthogonalDigraph& other) const
    {
        const std::vector<T> leftVertices = sortedVertices();
        const std::vector<T> rightVertices = other.sortedVertices();

        if (leftVertices != rightVertices) {
            return std::lexicographical_compare(
                leftVertices.begin(), leftVertices.end(),
                rightVertices.begin(), rightVertices.end()
            );
        }

        const std::vector<edge_value_type> leftEdges = sortedEdges();
        const std::vector<edge_value_type> rightEdges = other.sortedEdges();
        return std::lexicographical_compare(
            leftEdges.begin(), leftEdges.end(),
            rightEdges.begin(), rightEdges.end()
        );
    }

    bool operator>(const OrthogonalDigraph& other) const
    {
        return other < *this;
    }

    bool operator<=(const OrthogonalDigraph& other) const
    {
        return !(other < *this);
    }

    bool operator>=(const OrthogonalDigraph& other) const
    {
        return !(*this < other);
    }

private:
    auto findVertex(const T& value)
    {
        return std::find_if(vertices_.begin(), vertices_.end(),
                            [&value](const Vertex& vertex) { return vertex.value == value; });
    }

    auto findVertex(const T& value) const
    {
        return std::find_if(vertices_.cbegin(), vertices_.cend(),
                            [&value](const Vertex& vertex) { return vertex.value == value; });
    }

    Vertex* findVertexNode(const T& value)
    {
        auto position = findVertex(value);
        return position == vertices_.end() ? nullptr : &*position;
    }

    const Vertex* findVertexNode(const T& value) const
    {
        auto position = findVertex(value);
        return position == vertices_.cend() ? nullptr : &*position;
    }

    Vertex* requireVertexMutable(const T& value)
    {
        Vertex* vertex = findVertexNode(value);
        if (vertex == nullptr) {
            throw std::out_of_range("Vertex does not exist");
        }
        return vertex;
    }

    const Vertex* requireVertex(const T& value) const
    {
        const Vertex* vertex = findVertexNode(value);
        if (vertex == nullptr) {
            throw std::out_of_range("Vertex does not exist");
        }
        return vertex;
    }

    static Edge* findEdge(Vertex* from, Vertex* to)
    {
        for (Edge* edge = from->firstOutgoing; edge != nullptr; edge = edge->nextOutgoing) {
            if (edge->to == to) {
                return edge;
            }
        }
        return nullptr;
    }

    static const Edge* findEdge(const Vertex* from, const Vertex* to)
    {
        for (const Edge* edge = from->firstOutgoing; edge != nullptr; edge = edge->nextOutgoing) {
            if (edge->to == to) {
                return edge;
            }
        }
        return nullptr;
    }

    static Edge* firstNonLoopOutgoing(Vertex* vertex)
    {
        Edge* edge = vertex->firstOutgoing;
        while (edge != nullptr && edge->to == vertex) {
            edge = edge->nextOutgoing;
        }
        return edge;
    }

    static const Edge* firstNonLoopOutgoing(const Vertex* vertex)
    {
        const Edge* edge = vertex->firstOutgoing;
        while (edge != nullptr && edge->to == vertex) {
            edge = edge->nextOutgoing;
        }
        return edge;
    }

    void linkEdge(Edge* edge)
    {
        Vertex* from = edge->from;
        Vertex* to = edge->to;

        edge->previousOutgoing = from->lastOutgoing;
        if (from->lastOutgoing != nullptr) {
            from->lastOutgoing->nextOutgoing = edge;
        } else {
            from->firstOutgoing = edge;
        }
        from->lastOutgoing = edge;

        edge->previousIncoming = to->lastIncoming;
        if (to->lastIncoming != nullptr) {
            to->lastIncoming->nextIncoming = edge;
        } else {
            to->firstIncoming = edge;
        }
        to->lastIncoming = edge;
    }

    static void unlinkEdge(Edge* edge) noexcept
    {
        Vertex* from = edge->from;
        Vertex* to = edge->to;

        if (edge->previousOutgoing != nullptr) {
            edge->previousOutgoing->nextOutgoing = edge->nextOutgoing;
        } else {
            from->firstOutgoing = edge->nextOutgoing;
        }
        if (edge->nextOutgoing != nullptr) {
            edge->nextOutgoing->previousOutgoing = edge->previousOutgoing;
        } else {
            from->lastOutgoing = edge->previousOutgoing;
        }

        if (edge->previousIncoming != nullptr) {
            edge->previousIncoming->nextIncoming = edge->nextIncoming;
        } else {
            to->firstIncoming = edge->nextIncoming;
        }
        if (edge->nextIncoming != nullptr) {
            edge->nextIncoming->previousIncoming = edge->previousIncoming;
        } else {
            to->lastIncoming = edge->previousIncoming;
        }
    }

    void eraseEdgePointer(Edge* edge)
    {
        auto position = std::find_if(edges_.begin(), edges_.end(),
                                     [edge](Edge& candidate) { return &candidate == edge; });
        if (position == edges_.end()) {
            throw std::logic_error("Internal graph edge was not found");
        }
        unlinkEdge(edge);
        edges_.erase(position);
    }

    std::vector<T> sortedVertices() const
    {
        std::vector<T> result;
        result.reserve(vertices_.size());
        for (const Vertex& vertex : vertices_) {
            result.push_back(vertex.value);
        }
        std::sort(result.begin(), result.end());
        return result;
    }

    std::vector<edge_value_type> sortedEdges() const
    {
        std::vector<edge_value_type> result;
        result.reserve(edges_.size());
        for (const Edge& edge : edges_) {
            result.emplace_back(edge.from->value, edge.to->value);
        }
        std::sort(result.begin(), result.end());
        return result;
    }
};

template <typename T>
void swap(OrthogonalDigraph<T>& left, OrthogonalDigraph<T>& right) noexcept
{
    left.swap(right);
}

// Вывод использует итераторы контейнера и std::for_each.
template <typename T>
std::ostream& operator<<(std::ostream& output, const OrthogonalDigraph<T>& graph)
{
    output << "Vertices: [";
    bool first = true;
    std::for_each(graph.cbegin(), graph.cend(), [&output, &first](const T& vertex) {
        if (!first) {
            output << ", ";
        }
        output << vertex;
        first = false;
    });

    output << "]; Edges: [";
    first = true;
    std::for_each(graph.edgesCBegin(), graph.edgesCEnd(), [&output, &first](const auto& edge) {
        if (!first) {
            output << ", ";
        }
        output << edge.first << " -> " << edge.second;
        first = false;
    });
    output << "]";
    return output;
}

} // namespace lab4