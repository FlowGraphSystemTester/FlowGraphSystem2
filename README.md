# FlowGraphSystem

FlowGraphSystem is a system designed for flow analysis in flow networks. The system consists of three components. The main module, written in Java, is responsible for user interaction and managing the remaining modules. The other two modules are responsible for flow computation and cycle reduction. The cycle reduction module is described here: https://github.com/ZaumNort/GraphCycleReducer. The second module implements the minimum flow, maximum flow, Dinitz's algorithm, and feasible flow algorithms. The complete system is described in the accompanying scientific publication.

## System Requirements

The system requires an environment that meets the following requirements:

* Operating system: Windows 64-bit,
* Java Development Kit (JDK) version 21 installed.

## Running the System

To run the system, follow these steps:

1. Download this repository and https://github.com/ZaumNort/GraphCycleReducer.
2. Compile the C++ source code to generate the executable (.exe) files.
3. Compile the Java source code.
4. Open the `cppAppPaths.properties` configuration file and provide the full paths to the C++ executable files.
5. Run the Java application.

## Processed Data

The system processes capacitated flow networks (*capacitated networks*), defined as the following tuple:

$$
N_c = (V, E, l, c, s, t),
$$

where:

* $V$ – the set of vertices,
* $E$ – the set of edges,
* $l(u, v)$ – the lower flow bound for each edge $(u, v) \in E$,
* $c(u, v)$ – the upper flow capacity for edge $(u, v) \in E$,
* $s \in V$ – the designated source vertex,
* $t \in V$ – the designated sink vertex.

The system includes cycle removal functionality, allowing it to process both directed cyclic graphs (*DCGs*) and directed acyclic graphs (*DAGs*).

### Data Input Methods

Graphs can be loaded into the system in two ways:

1. by loading a text file containing a modified adjacency list,
2. by manually creating the graph using the built-in editor.

In the first case, click the **Load Graph** button in the menu panel and select the graph text file. If both the file structure and the graph are valid, the graph will be displayed in the main panel. Otherwise, an appropriate error message will be shown.

For manual graph creation, click the **Edit** button in the menu panel, specify the source and sink vertices, and enter the graph edges. After finishing, click the **Edit** button again to exit editing mode.

If the created graph is valid, it will be displayed in the main panel. Otherwise, an error message will be displayed, and the graph must be corrected.

The input data is validated both during data entry and throughout the system's operation to ensure correct functionality. Network validation is performed using the `FlowGraphSystemGUI/src/main/java/graphapp/service/FlowNetworkModelValidator.java` class.

The following conditions are verified:

1. whether the network contains a valid source and sink,
2. whether every edge has valid capacity constraints,
3. whether no vertex has a self-loop
4. whether all vertices are reachable from the source,
5. whether every vertex has a valid balance*.

A network satisfying these conditions is considered valid by the system.

*The balance is computed using the following formula:

$b(v) = Σ_{e ∈ in(v)} l(e) − Σ_{e ∈ out(v)} l(e),$

where:

* $b(v)$ - the balance of vertex $v$,
* $l(e)$ - the lower bound of edge $e$,
* $e ∈ in(v)$ - edges entering vertex $v$,
* $e ∈ out(v)$ - edges leaving vertex $v$.

### Input Data Format

Graphs are stored in text files. Their structure is an adjacency list extended with the source, sink, and information about the lower bound, current flow, and capacity of each edge.

Example of a correctly formatted graph:

```bash
4 //number of vertices
s //source
t //sink
s 1 1 2 3 //edges represented as: from, to, lower_bound, current_flow, capacity
s 2 1 2 3
1 t 1 2 3
2 t 1 2 3
```

## User Guide

![Main Window](images/main-window.png)

*Figure 1. Main application window.*

### Menu Buttons

The application can be controlled using the buttons available in the menu panel. Their functions are described below:

* **Load Graph** - Opens a file selection dialog for loading a graph from a text file. If the selected file is valid, the graph is displayed.
* **Save Graph** - Opens a file selection dialog for saving the current graph.
* **Refresh** - Redraws the currently loaded graph.
* **Edit** - Enables or disables graph editing mode.
* **Min Flow** - Runs the minimum flow algorithm. After the computation completes, the graph is redrawn.
* **Max Flow** - Runs the maximum flow algorithm. Before executing the actual algorithm, the feasible flow algorithm is executed. After the computation completes, the graph is redrawn.
* **Feasible Flow** - Runs the feasible flow algorithm. After the computation completes, the graph is redrawn.
* **Delete Cycles** - Runs the cycle reduction algorithm to transform the graph into its acyclic equivalent. After the computation completes, the graph is redrawn.

### Graph Visualization

Once a valid graph has been loaded, it is displayed in the application's main panel. The following color scheme is used:

* **Green vertex** - Network source.
* **Red vertex** - Network sink.
* **Blue edge** - Feasible flow.
* **Yellow edge** - Minimum flow.
* **Green edge** - Maximum flow.
* **Red edge** - Invalid flow.
* **Edge label** - Displays, from left to right, the lower bound, current flow, and capacity.

![Graph Legend](images/graph-legend.png)

*Figure 2. Graph Legend.*

### Graph Editing

To enter editing mode, click the **Edit** button in the menu. A table containing all graph edges will be displayed. For each edge, you can modify the source vertex, destination vertex, lower bound, upper capacity, and current flow value. Edges can also be added or removed. The network source and sink can also be changed.

After completing the modifications, click **Edit** again to exit editing mode. If the modified graph is valid, it will be redrawn. Otherwise, an error message will be displayed, and the graph must be corrected.

![Main Window Edit Mode](images/main-window-edit-mode.png)

*Figure 3. Main window in Edit Mode.*

## System Validation

### Testing Methodology

To verify the implemented algorithms, both their performance and correctness were evaluated.

Performance was assessed by measuring execution times on various flow network structures. Correctness was verified using unit tests.

The validation covered the minimum flow, feasible flow, and maximum flow algorithms. The results are described in the accompanying scientific publication.

### Performance Validation

A collection of different flow networks was prepared for performance evaluation.

The primary parameters considered during testing were the numbers of vertices and edges. Additionally, the generated networks contained different numbers of layers to evaluate the impact of graph depth on algorithm performance.

Two different connection strategies were used. In the first strategy, excluding the source and sink, each vertex is connected to one randomly selected vertex in the next layer. In the second strategy, every vertex is connected to every vertex in the next layer.

Using these two strategies made it possible to evaluate the influence of graph density on algorithm performance.

Each edge was assigned the default parameters: lower bound equal to 1, flow equal to 0, and capacity equal to $|V| − 1$.

The generator used to create the benchmark networks is available at `FlowGraphSystemGUI/src/main/java/graphapp/extras/NetworkGenerator.java` class.

Execution times were measured using the `System.nanoTime()` method provided by the Java Standard Library.

### Algorithm Correctness Validation

The correctness of the algorithms was verified using unit tests implemented with the Google Test framework.

The test cases included simple valid networks, computations on networks with existing flow, and sending flow in the reverse direction.

The tests verified whether the computed flow was indeed minimum, feasible, or maximum, while ensuring that the flow conservation and capacity constraints* were satisfied.

The unit tests are located in `FlowCalculator/tests`.

*These conditions are mathematically defined as follows:

1. Flow conservation:

   $Σ_{v : (u,v) ∈ E} f(u,v) − Σ_{v : (v,u) ∈ E} f(v,u) =$

   * $|f|,$ if $u = s$
   * $0,$ if $u ∈ V \ {s, t}$
   * $−|f|,$ if $u = t$

2. Capacity constraints:

   $l(u,v) ≤ f(u,v) ≤ c(u,v),  ∀(u,v) ∈ E.$
