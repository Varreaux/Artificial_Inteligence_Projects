"""Minimal A* solver for the 8-puzzle with Manhattan and Linear-Conflict heuristics.

Input format (7 lines):
- Lines 1-3: initial board (0..8, with 0 = blank)
- Line 4: blank line
- Lines 5-7: goal board

Output format (12 lines):
- Lines 1-3: initial board (copied)
- Line 4: blank line
- Lines 5-7: goal board (copied)
- Line 8: blank line
- Line 9: depth d (root depth = 0)
- Line 10: total nodes generated N (including root)
- Line 11: solution actions (L R U D), space-separated
- Line 12: f(n) values along the solution path, space-separated
"""

import heapq
from typing import List, Tuple, Dict, Optional


State = Tuple[int, ...]  # flat 9-tuple, 0 represents the blank


def parse_input_file(path: str) -> Tuple[State, State]:
	"""Read the 7-line input file and return (initial_state, goal_state).

	Both states are returned as flat 9-tuples of ints (row-major order).
	"""
	with open(path, "r") as f:
		lines = [line.rstrip() for line in f.readlines()]
		# Expect 7 lines: 3 initial, 1 blank, 3 goal
		init_rows = lines[0:3]
		goal_rows = lines[4:7]
		initial: List[int] = []
		goal: List[int] = []
		for row in init_rows:
			initial.extend(int(x) for x in row.split())
		for row in goal_rows:
			goal.extend(int(x) for x in row.split())
		return tuple(initial), tuple(goal)


def manhattan_distance(state: State, goal_positions: Dict[int, Tuple[int, int]]) -> int:
	"""h1: Sum of Manhattan distances of tiles to their goal positions."""
	distance = 0
	for idx, tile in enumerate(state):
		if tile == 0:
			continue
		r, c = divmod(idx, 3)
		gr, gc = goal_positions[tile]
		distance += abs(r - gr) + abs(c - gc)
	return distance


def linear_conflict(state: State, goal_positions: Dict[int, Tuple[int, int]]) -> int:
	"""Count linear conflicts in rows and columns.

	A linear conflict occurs when two tiles are in their goal row (or column)
	but appear in reverse order relative to their goal positions.
	"""
	conflicts = 0
	# Rows
	for r in range(3):
		row = [state[r * 3 + c] for c in range(3)]
		conflicts += _count_linear_conflicts_line(row, goal_positions, is_row=True, index=r)
	# Columns
	for c in range(3):
		col = [state[r * 3 + c] for r in range(3)]
		conflicts += _count_linear_conflicts_line(col, goal_positions, is_row=False, index=c)
	return conflicts


def _count_linear_conflicts_line(line: List[int], goal_pos: Dict[int, Tuple[int, int]], is_row: bool, index: int) -> int:
	"""Count conflicts inside a single row/column.

	Only consider tiles whose goal row/column equals this line's index.
	Conflicts equal the number of inversions by goal order in this line.
	"""
	# Consider only tiles that belong in this line in the goal state
	filtered: List[Tuple[int, int]] = []  # (tile, goal_index_in_line)
	for pos_in_line, tile in enumerate(line):
		if tile == 0:
			continue
		gr, gc = goal_pos[tile]
		if (is_row and gr == index) or ((not is_row) and gc == index):
			goal_index_in_line = gc if is_row else gr
			filtered.append((tile, goal_index_in_line))
	# Count inversions by goal index order
	conflicts = 0
	for i in range(len(filtered)):
		for j in range(i + 1, len(filtered)):
			if filtered[i][1] > filtered[j][1]:
				conflicts += 1
	return conflicts


def neighbors(state: State) -> List[Tuple[str, State]]:
	"""Generate legal moves from the blank position and resulting states.

	Returns a list of (action, state) where action in {L, R, U, D}.
	"""
	idx = state.index(0)
	r, c = divmod(idx, 3)
	moves = []
	def swap(sr: int, sc: int) -> State:
		i = r * 3 + c
		j = sr * 3 + sc
		lst = list(state)
		lst[i], lst[j] = lst[j], lst[i]
		return tuple(lst)
	if c > 0:
		moves.append(("L", swap(r, c - 1)))
	if c < 2:
		moves.append(("R", swap(r, c + 1)))
	if r > 0:
		moves.append(("U", swap(r - 1, c)))
	if r < 2:
		moves.append(("D", swap(r + 1, c)))
	return moves


def reconstruct_path(came_from: Dict[State, Tuple[Optional[State], str]], goal: State) -> List[str]:
	"""Walk parent pointers from goal to root to produce the action list."""
	moves: List[str] = []
	cur = goal
	while True:
		prev, action = came_from[cur]
		if prev is None:
			break
		moves.append(action)
		cur = prev
	moves.reverse()
	return moves


def compute_f_along_path(path_states: List[State], g_cost: Dict[State, int], h_func) -> List[int]:
	"""Compute f(n) = g(n) + h(n) for each state along the path."""
	return [g_cost[s] + h_func(s) for s in path_states]


def astar(initial: State, goal: State, heuristic: str) -> Tuple[List[str], List[int], int, int]:
	"""Run A* graph search from initial to goal with the chosen heuristic.

	Returns (actions, f_values_along_path, depth, nodes_generated).
	- actions: list of "L R U D" from root to goal
	- f_values_along_path: f-values for states along the solution path
	- depth: number of moves in the solution
	- nodes_generated: number of nodes pushed (including root)
	"""
	goal_positions: Dict[int, Tuple[int, int]] = {}
	for idx, tile in enumerate(goal):
		if tile == 0:
			continue
		goal_positions[tile] = divmod(idx, 3)

	def h1(s: State) -> int:
		return manhattan_distance(s, goal_positions)

	def h2(s: State) -> int:
		return h1(s) + 2 * linear_conflict(s, goal_positions)

	if heuristic == "h1":
		h = h1
	elif heuristic == "h2":
		h = h2
	else:
		raise ValueError("heuristic must be 'h1' or 'h2'")

	open_heap: List[Tuple[int, int, State]] = []
	g_cost: Dict[State, int] = {initial: 0}
	came_from: Dict[State, Tuple[Optional[State], str]] = {initial: (None, "")}
	entry_id = 0
	# Priority by f = g + h; tie-broken by insertion order (entry_id)
	heapq_item = (h(initial), entry_id, initial)
	heapq_push = heapq.heappush
	heapq_pop = heapq.heappop
	heapq_push(open_heap, heapq_item)
	closed: set[State] = set()  # visited states (graph search)
	nodes_generated = 1  # counting the root

	while open_heap:
		_, _, current = heapq.heappop(open_heap)
		if current in closed:
			continue
		closed.add(current)
		if current == goal:
			# reconstruct path
			actions = reconstruct_path(came_from, current)
			# build state path for f-values
			state_path: List[State] = []
			cur = current
			while True:
				state_path.append(cur)
				prev, _a = came_from[cur]
				if prev is None:
					break
				cur = prev
			state_path.reverse()
			f_values = compute_f_along_path(state_path, g_cost, h)
			depth = len(actions)
			return actions, f_values, depth, nodes_generated
		for action, nbr in neighbors(current):
			if nbr in closed:
				continue
			new_g = g_cost[current] + 1
			if new_g < g_cost.get(nbr, 1_000_000_000):
				g_cost[nbr] = new_g
				came_from[nbr] = (current, action)
				entry_id += 1
				heapq_push(open_heap, (new_g + h(nbr), entry_id, nbr))
				nodes_generated += 1

	raise RuntimeError("No solution found (input may be unsolvable)")


def read_board_as_lines(state: State) -> List[str]:
	return [f"{state[r*3]} {state[r*3+1]} {state[r*3+2]}" for r in range(3)]


def write_output(path: str, initial: State, goal: State, depth: int, nodes: int, actions: List[str], f_values: List[int]) -> None:
	"""Write the required 12-line output file in the exact format."""
	with open(path, "w") as f:
		for line in read_board_as_lines(initial):
			f.write(line + "\n")
		f.write("\n")
		for line in read_board_as_lines(goal):
			f.write(line + "\n")
		f.write("\n")
		f.write(str(depth) + "\n")
		f.write(str(nodes) + "\n")
		f.write(" ".join(actions) + "\n")
		f.write(" ".join(str(x) for x in f_values) + "\n")


def solve_file(input_path: str, output_path: str, heuristic: str) -> None:
	"""Convenience wrapper: parse input, run A*, write output."""
	initial, goal = parse_input_file(input_path)
	actions, f_values, depth, nodes = astar(initial, goal, heuristic)
	write_output(output_path, initial, goal, depth, nodes, actions, f_values)


if __name__ == "__main__":
	import argparse
	parser = argparse.ArgumentParser(description="8-puzzle A* solver")
	parser.add_argument("input", help="path to input file")
	parser.add_argument("output", help="path to output file")
	parser.add_argument("--heuristic", choices=["h1", "h2"], default="h1")
	args = parser.parse_args()
	solve_file(args.input, args.output, args.heuristic)


