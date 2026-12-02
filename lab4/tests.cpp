#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "orthogonal_digraph.hpp"
#include "sorting.hpp"
#include "student.hpp"

namespace {

int assertionsPassed = 0;

void require(bool condition, const std::string& message)
{
    if (!condition) {
        throw std::runtime_error(message);
    }
    ++assertionsPassed;
}

template <typename Exception, typename Function>
void requireThrows(Function function, const std::string& message)
{
    try {
        function();
    } catch (const Exception&) {
        ++assertionsPassed;
        return;
    } catch (...) {
        throw std::runtime_error(message + " (thrown exception has an unexpected type)");
    }

    throw std::runtime_error(message + " (exception was not thrown)");
}

struct SortItem
{
    int key;
    char label;
};

void testMergeSort()
{
    int values[] = {8, 3, 5, 3, 1, 9, 2};
    lab4::sorting::mergeSort(values);
    const int expected[] = {1, 2, 3, 3, 5, 8, 9};
    require(std::equal(std::begin(values), std::end(values), std::begin(expected)),
            "Merge Sort must order a C-style array in ascending order");

    // В этом случае правая половина сначала полностью переносится в буфер,
    // после чего в буфер дописываются оставшиеся элементы левой половины.
    int rightHalfFirst[] = {5, 7, 9, 1, 2, 3};
    lab4::sorting::mergeSort(rightHalfFirst);
    const int rightHalfExpected[] = {1, 2, 3, 5, 7, 9};
    require(std::equal(std::begin(rightHalfFirst), std::end(rightHalfFirst),
                       std::begin(rightHalfExpected)),
            "Merge Sort must correctly merge when the right half is smaller");

    std::vector<int> descending = {2, 8, 1, 5, 3};
    lab4::sorting::mergeSort(descending, std::greater<int>{});
    require(descending == std::vector<int>({8, 5, 3, 2, 1}),
            "Merge Sort must support a custom descending comparator");

    std::vector<int> vectorAscending = {6, 4, 5, 1, 3, 2};
    lab4::sorting::mergeSort(vectorAscending);
    require(vectorAscending == std::vector<int>({1, 2, 3, 4, 5, 6}),
            "Merge Sort must sort a vector with the default comparator");

    std::vector<int> empty;
    lab4::sorting::mergeSort(empty);
    require(empty.empty(), "Merge Sort must accept an empty vector");

    int single[] = {42};
    lab4::sorting::mergeSort(single);
    require(single[0] == 42, "Merge Sort must keep a one-element array unchanged");

    std::vector<int> alreadySorted = {-3, -1, 0, 4, 7};
    lab4::sorting::mergeSort(alreadySorted);
    require(alreadySorted == std::vector<int>({-3, -1, 0, 4, 7}),
            "Merge Sort must keep an already sorted vector unchanged");

    SortItem items[] = {{2, 'a'}, {1, 'b'}, {2, 'c'}, {1, 'd'}};
    lab4::sorting::mergeSort(items, [](const SortItem& left, const SortItem& right) {
        return left.key < right.key;
    });
    require(items[0].label == 'b' && items[1].label == 'd' &&
                items[2].label == 'a' && items[3].label == 'c',
            "Merge Sort must preserve the relative order of equivalent elements");

    std::vector<lab4::Student> students = {
        lab4::Student("Olga", 9.5),
        lab4::Student("Ivan", 7.4),
        lab4::Student("Maria", 9.2),
        lab4::Student("Alex", 8.5)
    };
    lab4::sorting::mergeSort(students);
    require(students[0].name() == "Ivan" && students[1].name() == "Alex" &&
                students[2].name() == "Maria" && students[3].name() == "Olga",
            "Merge Sort must work with the Student class");

    std::vector<int> invalidRange = {1, 2, 3};
    requireThrows<std::invalid_argument>([&]() {
        lab4::sorting::mergeSort(invalidRange.end(), invalidRange.begin());
    }, "Merge Sort must reject a reversed iterator range");
}

void testBozoSort()
{
    int values[] = {4, 1, 3, 2};
    lab4::sorting::bozoSort(values);
    require(std::is_sorted(std::begin(values), std::end(values)),
            "Bozo Sort must order a C-style array");

    std::vector<lab4::Student> students = {
        lab4::Student("Olga", 9.5),
        lab4::Student("Ivan", 7.4),
        lab4::Student("Maria", 9.2)
    };
    lab4::sorting::bozoSort(students);
    require(std::is_sorted(students.begin(), students.end()),
            "Bozo Sort must work with the Student class");

    std::vector<int> ascending = {3, 1, 2};
    lab4::sorting::bozoSort(ascending);
    require(std::is_sorted(ascending.begin(), ascending.end()),
            "Bozo Sort must sort a vector with the default comparator");

    std::vector<int> descending = {1, 5, 2, 4, 3};
    lab4::sorting::bozoSort(descending, std::greater<int>{});
    require(std::is_sorted(descending.begin(), descending.end(), std::greater<int>{}),
            "Bozo Sort must support a custom descending comparator");

    std::vector<int> empty;
    lab4::sorting::bozoSort(empty);
    require(empty.empty(), "Bozo Sort must accept an empty vector");

    int single[] = {17};
    lab4::sorting::bozoSort(single);
    require(single[0] == 17, "Bozo Sort must keep a one-element array unchanged");

    std::vector<int> alreadySorted = {1, 2, 3, 4};
    lab4::sorting::bozoSort(alreadySorted, std::less<int>{}, 0);
    require(alreadySorted == std::vector<int>({1, 2, 3, 4}),
            "Bozo Sort must return immediately for an already sorted range");

    std::vector<int> unsorted = {2, 1};
    requireThrows<std::runtime_error>([&]() {
        lab4::sorting::bozoSort(unsorted, std::less<int>{}, 0);
    }, "Bozo Sort must report that the attempt limit was reached");
    require(unsorted == std::vector<int>({2, 1}),
            "Bozo Sort with zero attempts must not modify the input");

    std::vector<int> invalidRange = {1, 2, 3};
    requireThrows<std::invalid_argument>([&]() {
        lab4::sorting::bozoSort(invalidRange.end(), invalidRange.begin());
    }, "Bozo Sort must reject a reversed iterator range");
}

void testStudent()
{
    const lab4::Student valid("Nina", 8.7);
    require(valid.name() == "Nina" && valid.averageGrade() == 8.7,
            "Student must store its name and average grade");

    requireThrows<std::invalid_argument>([]() {
        lab4::Student invalid("", 8.0);
        (void)invalid;
    }, "Student must reject an empty name");

    requireThrows<std::invalid_argument>([]() {
        lab4::Student invalid("Alex", -0.1);
        (void)invalid;
    }, "Student must reject a grade below zero");

    requireThrows<std::invalid_argument>([]() {
        lab4::Student invalid("Alex", 10.1);
        (void)invalid;
    }, "Student must reject a grade above ten");

    const lab4::Student first("Alex", 9.0);
    const lab4::Student second("Maria", 9.0);
    const lab4::Student third("Alex", 9.0);
    require(first < second, "Student ordering must compare names when grades are equal");
    require(first == third, "Student equality must compare both name and grade");
}

void testGraphBasicsAndErrors()
{
    lab4::OrthogonalDigraph<int> graph;
    require(graph.empty() && graph.size() == 0 && graph.vertexCount() == 0 && graph.edgeCount() == 0,
            "A new graph must be empty");

    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    require(!graph.empty() && graph.size() == 3 && graph.vertexCount() == 3,
            "Adding vertices must update the vertex count");
    require(graph.hasVertex(1) && graph.hasVertex(2) && !graph.hasVertex(4),
            "hasVertex must find existing vertices only");

    requireThrows<std::invalid_argument>([&]() {
        graph.addVertex(2);
    }, "The graph must reject a duplicate vertex");

    requireThrows<std::out_of_range>([&]() {
        graph.addEdge(1, 4);
    }, "The graph must reject an edge with a missing endpoint");

    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    require(graph.edgeCount() == 3 && graph.hasEdge(1, 2) && graph.hasEdge(1, 3),
            "Adding edges must update the edge count and edge lookup");
    require(!graph.hasEdge(3, 1) && !graph.hasEdge(1, 4),
            "Edge lookup must respect direction and missing vertices");

    requireThrows<std::invalid_argument>([&]() {
        graph.addEdge(1, 2);
    }, "The graph must reject a duplicate directed edge");

    require(graph.inDegree(1) == 0 && graph.outDegree(1) == 2 && graph.vertexDegree(1) == 2,
            "The graph must calculate the in-, out- and total degree of a vertex");
    require(graph.inDegree(3) == 2 && graph.outDegree(3) == 0 && graph.vertexDegree(3) == 2,
            "The graph must calculate degrees for a sink vertex");

    requireThrows<std::out_of_range>([&]() { (void)graph.inDegree(4); },
                                     "inDegree must reject a missing vertex");
    requireThrows<std::out_of_range>([&]() { (void)graph.outDegree(4); },
                                     "outDegree must reject a missing vertex");
    requireThrows<std::out_of_range>([&]() { (void)graph.vertexDegree(4); },
                                     "vertexDegree must reject a missing vertex");
    requireThrows<std::out_of_range>([&]() { (void)graph.edgeDegree(1, 4); },
                                     "edgeDegree must reject missing endpoints");
    requireThrows<std::out_of_range>([&]() { (void)graph.edgeDegree(3, 1); },
                                     "edgeDegree must reject a missing edge");

    graph.removeEdge(1, 3);
    require(graph.edgeCount() == 2 && !graph.hasEdge(1, 3) && graph.hasEdge(1, 2),
            "removeEdge must remove only the requested directed edge");
    requireThrows<std::out_of_range>([&]() { graph.removeEdge(1, 3); },
                                     "removeEdge must reject a missing edge");
    requireThrows<std::out_of_range>([&]() { graph.removeVertex(4); },
                                     "removeVertex must reject a missing vertex");

    graph.clear();
    require(graph.empty() && graph.vertexCount() == 0 && graph.edgeCount() == 0,
            "clear must remove all vertices and edges");
}

void testGraphLoopsAndEdgeDegree()
{
    lab4::OrthogonalDigraph<int> graph;
    for (int value = 1; value <= 4; ++value) {
        graph.addVertex(value);
    }

    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 3);
    graph.addEdge(3, 1);
    graph.addEdge(4, 4);

    // Для ребра 1 -> 2 смежными по вершинам являются три остальных ребра.
    require(graph.edgeDegree(1, 2) == 3,
            "edgeDegree must count other edges sharing at least one endpoint");

    graph.addEdge(1, 1);
    require(graph.inDegree(1) == 2 && graph.outDegree(1) == 3 && graph.vertexDegree(1) == 5,
            "A loop must contribute to both in-degree and out-degree");
    require(graph.hasEdge(1, 1), "The graph must support a loop");

    graph.removeVertex(1);
    require(!graph.hasVertex(1) && graph.vertexCount() == 3 && graph.edgeCount() == 2,
            "Removing a vertex must also remove all incident edges, including a loop");
    require(graph.hasEdge(2, 3) && graph.hasEdge(4, 4),
            "Removing a vertex must preserve unrelated edges and disconnected components");
}

void testGraphVertexIterators()
{
    lab4::OrthogonalDigraph<int> graph;
    graph.addVertex(10);
    graph.addVertex(20);
    graph.addVertex(30);

    std::vector<int> forward(graph.begin(), graph.end());
    require(forward == std::vector<int>({10, 20, 30}),
            "Vertex iterators must traverse vertices in insertion order");

    auto iterator = graph.begin();
    require(*iterator == 10, "Vertex iterator dereference must return the vertex value");
    ++iterator;
    require(*iterator == 20, "Prefix increment must move to the next vertex");
    auto previous = iterator++;
    require(*previous == 20 && *iterator == 30,
            "Postfix increment must return the previous iterator");
    --iterator;
    require(*iterator == 20, "Prefix decrement must move to the previous vertex");
    auto old = iterator--;
    require(*old == 20 && *iterator == 10,
            "Postfix decrement must return the previous iterator");

    std::vector<int> backward(graph.rbegin(), graph.rend());
    require(backward == std::vector<int>({30, 20, 10}),
            "Reverse vertex iterators must traverse vertices backwards");

    const auto& constGraph = graph;
    std::vector<int> constValues(constGraph.cbegin(), constGraph.cend());
    require(constValues == forward, "Const vertex iterators must traverse the graph");
    lab4::OrthogonalDigraph<int>::const_iterator converted = graph.begin();
    require(*converted == 10, "A mutable vertex iterator must convert to a const iterator");

    std::vector<int> constReverse(constGraph.crbegin(), constGraph.crend());
    require(constReverse == backward, "Const reverse vertex iterators must traverse backwards");
}

void testGraphEdgeIterators()
{
    lab4::OrthogonalDigraph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(3, 1);

    std::vector<std::pair<int, int>> edges;
    for (auto iterator = graph.edgesBegin(); iterator != graph.edgesEnd(); ++iterator) {
        const auto edge = *iterator;
        edges.emplace_back(edge.first, edge.second);
    }
    require(edges == std::vector<std::pair<int, int>>({{1, 2}, {2, 3}, {3, 1}}),
            "Edge iterators must traverse all edges in insertion order");

    auto edgeIterator = graph.edgesBegin();
    require(edgeIterator->first == 1 && edgeIterator->second == 2,
            "Edge iterator arrow access must expose the two endpoints");
    ++edgeIterator;
    require((*edgeIterator).first == 2 && (*edgeIterator).second == 3,
            "Edge iterator dereference must expose the two endpoints");
    --edgeIterator;
    require((*edgeIterator).first == 1, "Edge iterators must support decrement");

    std::vector<std::pair<int, int>> reverseEdges;
    for (auto iterator = graph.edgesRBegin(); iterator != graph.edgesREnd(); ++iterator) {
        reverseEdges.emplace_back((*iterator).first, (*iterator).second);
    }
    require(reverseEdges == std::vector<std::pair<int, int>>({{3, 1}, {2, 3}, {1, 2}}),
            "Reverse edge iterators must traverse edges backwards");

    const auto& constGraph = graph;
    std::vector<std::pair<int, int>> constEdges;
    for (auto iterator = constGraph.edgesCBegin(); iterator != constGraph.edgesCEnd(); ++iterator) {
        constEdges.emplace_back(iterator->first, iterator->second);
    }
    require(constEdges == edges, "Const edge iterators must traverse all edges");

    std::vector<std::pair<int, int>> constReverse;
    for (auto iterator = constGraph.edgesCRBegin(); iterator != constGraph.edgesCREnd(); ++iterator) {
        constReverse.emplace_back((*iterator).first, (*iterator).second);
    }
    require(constReverse == reverseEdges,
            "Const reverse edge iterators must traverse edges backwards");

    lab4::OrthogonalDigraph<int>::const_edge_iterator converted = graph.edgesBegin();
    require(converted->first == 1, "A mutable edge iterator must convert to a const iterator");
}

void testGraphIncidentAndAdjacentIterators()
{
    lab4::OrthogonalDigraph<int> graph;
    for (int value = 1; value <= 5; ++value) {
        graph.addVertex(value);
    }

    graph.addEdge(1, 2);
    graph.addEdge(3, 1);
    graph.addEdge(1, 3);
    graph.addEdge(4, 1);
    graph.addEdge(1, 1);

    std::vector<std::pair<int, int>> incident;
    for (auto iterator = graph.incidentEdgesBegin(1);
         iterator != graph.incidentEdgesEnd(1); ++iterator) {
        const auto edge = *iterator;
        incident.emplace_back(edge.first, edge.second);
    }
    require(incident == std::vector<std::pair<int, int>>({
                {3, 1}, {4, 1}, {1, 1}, {1, 2}, {1, 3}}),
            "Incident edge iterators must traverse incoming then outgoing edges, counting a loop once");

    const std::vector<std::pair<int, int>> forwardIncident = incident;

    std::vector<std::pair<int, int>> reverseIncident;
    for (auto iterator = graph.incidentEdgesRBegin(1);
         iterator != graph.incidentEdgesREnd(1); ++iterator) {
        const auto edge = *iterator;
        reverseIncident.emplace_back(edge.first, edge.second);
    }
    std::reverse(incident.begin(), incident.end());
    require(reverseIncident == incident,
            "Reverse incident edge iterators must traverse the incident edges backwards");

    auto incidentEnd = graph.incidentEdgesEnd(1);
    --incidentEnd;
    require((*incidentEnd).first == 1 && (*incidentEnd).second == 3,
            "Decrementing incidentEdgesEnd must reach the last incident edge");

    const auto& constGraph = graph;
    std::vector<std::pair<int, int>> constIncident;
    for (auto iterator = constGraph.incidentEdgesCBegin(1);
         iterator != constGraph.incidentEdgesCEnd(1); ++iterator) {
        constIncident.emplace_back((*iterator).first, (*iterator).second);
    }
    require(constIncident == forwardIncident,
            "Const incident edge iterators must traverse the incident edges");

    std::vector<std::pair<int, int>> constReverseIncident;
    for (auto iterator = constGraph.incidentEdgesCRBegin(1);
         iterator != constGraph.incidentEdgesCREnd(1); ++iterator) {
        constReverseIncident.emplace_back((*iterator).first, (*iterator).second);
    }
    require(constReverseIncident == incident,
            "Const reverse incident iterators must traverse incident edges backwards");

    std::vector<int> adjacent;
    for (auto iterator = graph.adjacentVerticesBegin(1);
         iterator != graph.adjacentVerticesEnd(1); ++iterator) {
        adjacent.push_back(*iterator);
    }
    require(adjacent == std::vector<int>({2, 3, 1}),
            "Adjacent vertex iterators must return destinations of outgoing edges");

    std::vector<int> reverseAdjacent;
    for (auto iterator = graph.adjacentVerticesRBegin(1);
         iterator != graph.adjacentVerticesREnd(1); ++iterator) {
        reverseAdjacent.push_back(*iterator);
    }
    require(reverseAdjacent == std::vector<int>({1, 3, 2}),
            "Reverse adjacent vertex iterators must traverse neighbours backwards");

    auto adjacentEnd = graph.adjacentVerticesEnd(1);
    --adjacentEnd;
    require(*adjacentEnd == 1, "Decrementing adjacentVerticesEnd must reach the last neighbour");

    std::vector<int> constAdjacent;
    for (auto iterator = constGraph.adjacentVerticesCBegin(1);
         iterator != constGraph.adjacentVerticesCEnd(1); ++iterator) {
        constAdjacent.push_back(*iterator);
    }
    require(constAdjacent == adjacent, "Const adjacent vertex iterators must traverse neighbours");

    std::vector<int> constReverseAdjacent;
    for (auto iterator = constGraph.adjacentVerticesCRBegin(1);
         iterator != constGraph.adjacentVerticesCREnd(1); ++iterator) {
        constReverseAdjacent.push_back(*iterator);
    }
    require(constReverseAdjacent == reverseAdjacent,
            "Const reverse adjacent vertex iterators must traverse neighbours backwards");

    require(graph.incidentEdgesBegin(5) == graph.incidentEdgesEnd(5) &&
                graph.adjacentVerticesBegin(5) == graph.adjacentVerticesEnd(5),
            "Incident and adjacent iterators must support a vertex without incident edges");

    requireThrows<std::out_of_range>([&]() { (void)graph.incidentEdgesBegin(99); },
                                     "Incident edge iterators must reject a missing vertex");
    requireThrows<std::out_of_range>([&]() { (void)graph.adjacentVerticesBegin(99); },
                                     "Adjacent vertex iterators must reject a missing vertex");
}

void testGraphEraseByIterator()
{
    lab4::OrthogonalDigraph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);

    auto nextVertex = graph.eraseVertex(graph.begin());
    require(*nextVertex == 2 && graph.vertexCount() == 2 && graph.edgeCount() == 1,
            "eraseVertex must return the next vertex and remove incident edges");

    lab4::OrthogonalDigraph<int>::const_iterator constVertex = graph.cbegin();
    nextVertex = graph.eraseVertex(constVertex);
    require(*nextVertex == 3 && graph.vertexCount() == 1 && graph.edgeCount() == 0,
            "eraseVertex must accept a const vertex iterator");

    graph.addVertex(4);
    graph.addEdge(3, 4);
    graph.addEdge(4, 3);
    auto nextEdge = graph.eraseEdge(graph.edgesBegin());
    require(nextEdge != graph.edgesEnd() && (*nextEdge).first == 4 && (*nextEdge).second == 3 &&
                graph.edgeCount() == 1,
            "eraseEdge must return the next edge and unlink the selected edge");

    lab4::OrthogonalDigraph<int>::const_edge_iterator constEdge = graph.edgesCBegin();
    nextEdge = graph.eraseEdge(constEdge);
    require(nextEdge == graph.edgesEnd() && graph.edgeCount() == 0,
            "eraseEdge must accept a const edge iterator");

    lab4::OrthogonalDigraph<int> another;
    another.addVertex(7);
    requireThrows<std::invalid_argument>([&]() { graph.eraseVertex(another.begin()); },
                                         "eraseVertex must reject an iterator from another graph");
    requireThrows<std::invalid_argument>([&]() { graph.eraseVertex(graph.end()); },
                                         "eraseVertex must reject the end iterator");
    requireThrows<std::invalid_argument>([&]() { graph.eraseEdge(another.edgesEnd()); },
                                         "eraseEdge must reject an iterator from another graph");
    requireThrows<std::invalid_argument>([&]() { graph.eraseEdge(graph.edgesEnd()); },
                                         "eraseEdge must reject the end iterator");
}

void testGraphCopyAssignmentAndComparison()
{
    lab4::OrthogonalDigraph<int> original;
    original.addVertex(1);
    original.addVertex(2);
    original.addVertex(3);
    original.addEdge(1, 2);
    original.addEdge(2, 3);

    lab4::OrthogonalDigraph<int> copied(original);
    require(copied == original && copied.vertexCount() == 3 && copied.edgeCount() == 2,
            "The copy constructor must copy all vertices and edges");
    copied.removeVertex(2);
    require(original.hasVertex(2) && original.hasEdge(1, 2) && copied.edgeCount() == 0,
            "A copied graph must be independent of the original");

    lab4::OrthogonalDigraph<int> assigned;
    assigned.addVertex(99);
    assigned = original;
    require(assigned == original, "Copy assignment must replace the destination graph");
    assigned = assigned;
    require(assigned == original, "Self-assignment must preserve the graph");
    assigned.addVertex(4);
    require(!original.hasVertex(4), "An assigned graph must be independent of its source");

    lab4::OrthogonalDigraph<int> sameContentsDifferentOrder;
    sameContentsDifferentOrder.addVertex(3);
    sameContentsDifferentOrder.addVertex(2);
    sameContentsDifferentOrder.addVertex(1);
    sameContentsDifferentOrder.addEdge(2, 3);
    sameContentsDifferentOrder.addEdge(1, 2);
    require(original == sameContentsDifferentOrder,
            "Graph equality must compare contents, not insertion order");
    require(!(original != sameContentsDifferentOrder),
            "Graph inequality must be the inverse of equality");

    lab4::OrthogonalDigraph<int> differentDirection;
    differentDirection.addVertex(1);
    differentDirection.addVertex(2);
    differentDirection.addVertex(3);
    differentDirection.addEdge(2, 1);
    differentDirection.addEdge(3, 2);
    require(original != differentDirection && !(original == differentDirection),
            "Graph equality must distinguish opposite edge directions");

    lab4::OrthogonalDigraph<int> smaller;
    smaller.addVertex(1);
    require(smaller < original && original > smaller,
            "Graph ordering must compare sorted vertex and edge collections");
    require(smaller <= original && original >= smaller,
            "Non-strict graph comparisons must agree with strict ordering");
    require(original <= sameContentsDifferentOrder && original >= sameContentsDifferentOrder,
            "Equal graphs must satisfy both non-strict comparisons");

    lab4::OrthogonalDigraph<int> empty;
    require(empty < smaller && smaller > empty,
            "An empty graph must compare before a graph containing vertices");
    std::ostringstream emptyOutput;
    emptyOutput << empty;
    require(emptyOutput.str() == "Vertices: []; Edges: []",
            "Graph output must handle an empty graph");

    lab4::OrthogonalDigraph<int> cleared(original);
    cleared.clear();
    require(cleared.empty() && cleared.edgeCount() == 0,
            "A copied graph can be cleared independently");

    lab4::OrthogonalDigraph<int> swapped;
    swapped.addVertex(77);
    swap(swapped, empty);
    require(swapped.empty() && empty.hasVertex(77),
            "The non-member swap function must exchange graph contents");
}

void testGraphWithCustomTypeAndOutput()
{
    using Student = lab4::Student;
    lab4::OrthogonalDigraph<Student> graph;

    const Student anna("Anna", 9.5);
    const Student boris("Boris", 8.0);
    const Student vera("Vera", 9.0);
    graph.addVertex(anna);
    graph.addVertex(boris);
    graph.addVertex(vera);
    graph.addEdge(anna, boris);
    graph.addEdge(boris, vera);

    require(graph.hasVertex(anna) && graph.hasEdge(anna, boris),
            "The graph template must support a user-defined vertex type");

    std::ostringstream output;
    output << graph;
    require(output.str().find("Vertices:") != std::string::npos &&
                output.str().find("Anna") != std::string::npos &&
                output.str().find("Anna (9.5) -> Boris (8)") != std::string::npos,
            "Graph output must print vertices and directed edges");

    std::vector<Student> sorted;
    std::for_each(graph.cbegin(), graph.cend(), [&sorted](const Student& student) {
        sorted.push_back(student);
    });
    lab4::sorting::mergeSort(sorted);
    require(sorted[0].name() == "Boris" && sorted[1].name() == "Vera" &&
                sorted[2].name() == "Anna",
            "The generic traversal and sorting must work with Student vertices");
}

struct TestCase
{
    const char* name;
    void (*function)();
};

} // namespace

int main()
{
    const TestCase tests[] = {
        {"Merge Sort", testMergeSort},
        {"Bozo Sort", testBozoSort},
        {"Student", testStudent},
        {"Graph basics and errors", testGraphBasicsAndErrors},
        {"Graph loops and edge degree", testGraphLoopsAndEdgeDegree},
        {"Graph vertex iterators", testGraphVertexIterators},
        {"Graph edge iterators", testGraphEdgeIterators},
        {"Graph incident and adjacent iterators", testGraphIncidentAndAdjacentIterators},
        {"Graph erase by iterator", testGraphEraseByIterator},
        {"Graph copy, assignment and comparison", testGraphCopyAssignmentAndComparison},
        {"Graph with custom type and output", testGraphWithCustomTypeAndOutput}
    };

    int failed = 0;
    for (const TestCase& test : tests) {
        const int assertionsBefore = assertionsPassed;
        try {
            test.function();
            std::cout << "[PASS] " << test.name << " ("
                      << assertionsPassed - assertionsBefore << " checks)\n";
        } catch (const std::exception& error) {
            ++failed;
            std::cout << "[FAIL] " << test.name << ": " << error.what() << '\n';
        } catch (...) {
            ++failed;
            std::cout << "[FAIL] " << test.name << ": unknown exception\n";
        }
    }

    std::cout << "\nAssertions passed: " << assertionsPassed << '\n';
    std::cout << "Test groups failed: " << failed << " of "
              << sizeof(tests) / sizeof(tests[0]) << '\n';

    return failed == 0 ? 0 : 1;
}