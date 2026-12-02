#pragma once

#include <cstddef>
#include <iterator>
#include <list>
#include <type_traits>
#include <utility>

namespace lab4 {

template <typename T>
class OrthogonalDigraph;

namespace detail {

template <typename T>
struct DigraphEdge;

template <typename T>
struct DigraphVertex
{
    T value;
    DigraphEdge<T>* firstOutgoing = nullptr;
    DigraphEdge<T>* lastOutgoing = nullptr;
    DigraphEdge<T>* firstIncoming = nullptr;
    DigraphEdge<T>* lastIncoming = nullptr;

    explicit DigraphVertex(const T& vertexValue) : value(vertexValue) {}
};

template <typename T>
struct DigraphEdge
{
    DigraphVertex<T>* from;
    DigraphVertex<T>* to;

    DigraphEdge<T>* nextOutgoing = nullptr;
    DigraphEdge<T>* previousOutgoing = nullptr;
    DigraphEdge<T>* nextIncoming = nullptr;
    DigraphEdge<T>* previousIncoming = nullptr;

    DigraphEdge(DigraphVertex<T>* source, DigraphVertex<T>* destination)
        : from(source), to(destination) {}
};

template <typename T>
struct DigraphEdgeReference
{
    const T& first;
    const T& second;
};

template <typename T>
struct DigraphEdgeArrowProxy
{
    DigraphEdgeReference<T> value;

    const DigraphEdgeReference<T>* operator->() const
    {
        return &value;
    }
};

template <typename T, bool IsConst>
class DigraphVertexIterator
    {
    private:
        using GraphPointer = std::conditional_t<IsConst, const OrthogonalDigraph<T>*, OrthogonalDigraph<T>*>;
        using BaseIterator = std::conditional_t<IsConst,
                                                typename std::list<DigraphVertex<T>>::const_iterator,
                                                typename std::list<DigraphVertex<T>>::iterator>;

        GraphPointer graph_ = nullptr;
        BaseIterator current_{};

        DigraphVertexIterator(GraphPointer graph, BaseIterator current)
            : graph_(graph), current_(current) {}

        friend class ::lab4::OrthogonalDigraph<T>;
        template <typename, bool>
        friend class DigraphVertexIterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using reference = std::conditional_t<IsConst, const T&, T&>;
        using pointer = std::conditional_t<IsConst, const T*, T*>;

        DigraphVertexIterator() = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        DigraphVertexIterator(const DigraphVertexIterator<T, OtherConst>& other)
            : graph_(other.graph_), current_(other.current_) {}

        reference operator*() const
        {
            return current_->value;
        }

        pointer operator->() const
        {
            return &current_->value;
        }

        DigraphVertexIterator& operator++()
        {
            ++current_;
            return *this;
        }

        DigraphVertexIterator operator++(int)
        {
            DigraphVertexIterator copy(*this);
            ++(*this);
            return copy;
        }

        DigraphVertexIterator& operator--()
        {
            --current_;
            return *this;
        }

        DigraphVertexIterator operator--(int)
        {
            DigraphVertexIterator copy(*this);
            --(*this);
            return copy;
        }

        template <bool OtherConst>
        bool operator==(const DigraphVertexIterator<T, OtherConst>& other) const
        {
            return graph_ == other.graph_ && current_ == other.current_;
        }

        template <bool OtherConst>
        bool operator!=(const DigraphVertexIterator<T, OtherConst>& other) const
        {
            return !(*this == other);
        }
    };

template <typename T, bool IsConst>
class DigraphEdgeIterator
    {
    private:
        using GraphPointer = std::conditional_t<IsConst, const OrthogonalDigraph<T>*, OrthogonalDigraph<T>*>;
        using BaseIterator = std::conditional_t<IsConst,
                                                typename std::list<DigraphEdge<T>>::const_iterator,
                                                typename std::list<DigraphEdge<T>>::iterator>;

        GraphPointer graph_ = nullptr;
        BaseIterator current_{};

        DigraphEdgeIterator(GraphPointer graph, BaseIterator current)
            : graph_(graph), current_(current) {}

        friend class ::lab4::OrthogonalDigraph<T>;
        template <typename, bool>
        friend class DigraphEdgeIterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::pair<T, T>;
        using difference_type = std::ptrdiff_t;
        using reference = DigraphEdgeReference<T>;
        using pointer = DigraphEdgeArrowProxy<T>;

        DigraphEdgeIterator() = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        DigraphEdgeIterator(const DigraphEdgeIterator<T, OtherConst>& other)
            : graph_(other.graph_), current_(other.current_) {}

        reference operator*() const
        {
            return {current_->from->value, current_->to->value};
        }

        pointer operator->() const
        {
            return {operator*()};
        }

        DigraphEdgeIterator& operator++()
        {
            ++current_;
            return *this;
        }

        DigraphEdgeIterator operator++(int)
        {
            DigraphEdgeIterator copy(*this);
            ++(*this);
            return copy;
        }

        DigraphEdgeIterator& operator--()
        {
            --current_;
            return *this;
        }

        DigraphEdgeIterator operator--(int)
        {
            DigraphEdgeIterator copy(*this);
            --(*this);
            return copy;
        }

        template <bool OtherConst>
        bool operator==(const DigraphEdgeIterator<T, OtherConst>& other) const
        {
            return graph_ == other.graph_ && current_ == other.current_;
        }

        template <bool OtherConst>
        bool operator!=(const DigraphEdgeIterator<T, OtherConst>& other) const
        {
            return !(*this == other);
        }
    };

template <typename T, bool IsConst>
class DigraphIncidentEdgeIterator
    {
    private:
        using GraphPointer = std::conditional_t<IsConst, const OrthogonalDigraph<T>*, OrthogonalDigraph<T>*>;
        using VertexPointer = std::conditional_t<IsConst, const DigraphVertex<T>*, DigraphVertex<T>*>;
        using EdgePointer = std::conditional_t<IsConst, const DigraphEdge<T>*, DigraphEdge<T>*>;

        GraphPointer graph_ = nullptr;
        VertexPointer vertex_ = nullptr;
        EdgePointer current_ = nullptr;
        bool outgoing_ = true;

        DigraphIncidentEdgeIterator(GraphPointer graph,
                                  VertexPointer vertex,
                                  EdgePointer current,
                                  bool outgoing)
            : graph_(graph), vertex_(vertex), current_(current), outgoing_(outgoing) {}

        static EdgePointer nextNonLoopOutgoing(EdgePointer edge, VertexPointer vertex)
        {
            while (edge != nullptr && edge->to == vertex) {
                edge = edge->nextOutgoing;
            }
            return edge;
        }

        static EdgePointer previousNonLoopOutgoing(EdgePointer edge, VertexPointer vertex)
        {
            while (edge != nullptr && edge->to == vertex) {
                edge = edge->previousOutgoing;
            }
            return edge;
        }

        friend class ::lab4::OrthogonalDigraph<T>;
        template <typename, bool>
        friend class DigraphIncidentEdgeIterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::pair<T, T>;
        using difference_type = std::ptrdiff_t;
        using reference = DigraphEdgeReference<T>;
        using pointer = DigraphEdgeArrowProxy<T>;

        DigraphIncidentEdgeIterator() = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        DigraphIncidentEdgeIterator(const DigraphIncidentEdgeIterator<T, OtherConst>& other)
            : graph_(other.graph_),
              vertex_(other.vertex_),
              current_(other.current_),
              outgoing_(other.outgoing_) {}

        reference operator*() const
        {
            return {current_->from->value, current_->to->value};
        }

        pointer operator->() const
        {
            return {operator*()};
        }

        DigraphIncidentEdgeIterator& operator++()
        {
            if (!outgoing_) {
                if (current_->nextIncoming != nullptr) {
                    current_ = current_->nextIncoming;
                } else {
                    outgoing_ = true;
                    current_ = nextNonLoopOutgoing(vertex_->firstOutgoing, vertex_);
                }
            } else {
                current_ = nextNonLoopOutgoing(current_->nextOutgoing, vertex_);
            }

            return *this;
        }

        DigraphIncidentEdgeIterator operator++(int)
        {
            DigraphIncidentEdgeIterator copy(*this);
            ++(*this);
            return copy;
        }

        DigraphIncidentEdgeIterator& operator--()
        {
            if (current_ == nullptr) {
                // Для --end() сначала ищем последнее исходящее ребро,
                // затем последнее входящее.
                current_ = previousNonLoopOutgoing(vertex_->lastOutgoing, vertex_);
                if (current_ == nullptr) {
                    outgoing_ = false;
                    current_ = vertex_->lastIncoming;
                } else {
                    outgoing_ = true;
                }
            } else if (outgoing_) {
                EdgePointer previous = previousNonLoopOutgoing(current_->previousOutgoing, vertex_);
                if (previous != nullptr) {
                    current_ = previous;
                } else {
                    outgoing_ = false;
                    current_ = vertex_->lastIncoming;
                }
            } else {
                current_ = current_->previousIncoming;
            }

            return *this;
        }

        DigraphIncidentEdgeIterator operator--(int)
        {
            DigraphIncidentEdgeIterator copy(*this);
            --(*this);
            return copy;
        }

        template <bool OtherConst>
        bool operator==(const DigraphIncidentEdgeIterator<T, OtherConst>& other) const
        {
            return graph_ == other.graph_ && vertex_ == other.vertex_ &&
                   current_ == other.current_ && outgoing_ == other.outgoing_;
        }

        template <bool OtherConst>
        bool operator!=(const DigraphIncidentEdgeIterator<T, OtherConst>& other) const
        {
            return !(*this == other);
        }
    };

template <typename T, bool IsConst>
class DigraphAdjacentVertexIterator
    {
    private:
        using GraphPointer = std::conditional_t<IsConst, const OrthogonalDigraph<T>*, OrthogonalDigraph<T>*>;
        using VertexPointer = std::conditional_t<IsConst, const DigraphVertex<T>*, DigraphVertex<T>*>;
        using EdgePointer = std::conditional_t<IsConst, const DigraphEdge<T>*, DigraphEdge<T>*>;

        GraphPointer graph_ = nullptr;
        VertexPointer source_ = nullptr;
        EdgePointer current_ = nullptr;

        DigraphAdjacentVertexIterator(GraphPointer graph, VertexPointer source, EdgePointer current)
            : graph_(graph), source_(source), current_(current) {}

        friend class ::lab4::OrthogonalDigraph<T>;
        template <typename, bool>
        friend class DigraphAdjacentVertexIterator;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using reference = std::conditional_t<IsConst, const T&, T&>;
        using pointer = std::conditional_t<IsConst, const T*, T*>;

        DigraphAdjacentVertexIterator() = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        DigraphAdjacentVertexIterator(const DigraphAdjacentVertexIterator<T, OtherConst>& other)
            : graph_(other.graph_), source_(other.source_), current_(other.current_) {}

        reference operator*() const
        {
            return current_->to->value;
        }

        pointer operator->() const
        {
            return &current_->to->value;
        }

        DigraphAdjacentVertexIterator& operator++()
        {
            current_ = current_->nextOutgoing;
            return *this;
        }

        DigraphAdjacentVertexIterator operator++(int)
        {
            DigraphAdjacentVertexIterator copy(*this);
            ++(*this);
            return copy;
        }

        DigraphAdjacentVertexIterator& operator--()
        {
            if (current_ == nullptr) {
                current_ = source_->lastOutgoing;
            } else {
                current_ = current_->previousOutgoing;
            }
            return *this;
        }

        DigraphAdjacentVertexIterator operator--(int)
        {
            DigraphAdjacentVertexIterator copy(*this);
            --(*this);
            return copy;
        }

        template <bool OtherConst>
        bool operator==(const DigraphAdjacentVertexIterator<T, OtherConst>& other) const
        {
            return graph_ == other.graph_ && source_ == other.source_ && current_ == other.current_;
        }

        template <bool OtherConst>
        bool operator!=(const DigraphAdjacentVertexIterator<T, OtherConst>& other) const
        {
            return !(*this == other);
        }
    };


} // namespace detail
} // namespace lab4