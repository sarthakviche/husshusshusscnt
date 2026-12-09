# Q16 – Network Routing: Shortest Path, RIP (Bellman-Ford), OSPF

Enter node count, link count, undirected links `u v cost`, and source node (0-based IDs). The program demonstrates Dijkstra (shortest path / OSPF-style link-state calculation) and Bellman-Ford (RIP distance-vector concept). Costs must be nonnegative in this lab implementation.

RIP is an actual distance-vector protocol with hop-count metric and protocol timers/updates; this program demonstrates the underlying Bellman-Ford distance calculation, not a full interoperable RIP implementation. OSPF is a full link-state protocol; this program demonstrates its SPF/Dijkstra core, not packet exchange or LSDB flooding.
