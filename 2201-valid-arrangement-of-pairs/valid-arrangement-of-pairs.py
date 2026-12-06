from collections import defaultdict


class Solution:

  def validArrangement(self, pairs: list[list[int]]) -> list[list[int]]:
    adj: dict[int, list[int]] = defaultdict(list)
    degree_diff: dict[int, int] = defaultdict(int)

    for u, v in pairs:
      adj[u].append(v)
      degree_diff[u] += 1
      degree_diff[v] -= 1

    # Start at the unique node with out_deg - in_deg == 1 if one exists
    start = pairs[0][0]
    for node, diff in degree_diff.items():
      if diff == 1:
        start = node
        break

    path_edges: list[list[int]] = []

    def dfs(u: int) -> None:
      while adj[u]:
        v = adj[u].pop()
        dfs(v)
        path_edges.append([u, v])

    dfs(start)
    path_edges.reverse()
    return path_edges