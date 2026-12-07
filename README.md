# Bengaluru Metro Route Finder

A menu-driven C program that finds a route with the fewest station-to-station connections across the Purple, Green, and Yellow lines of Bengaluru Metro. It prints each upcoming station and the line used for that connection.

> This is a student project model, not a live travel app. It does not show train locations, arrival times, fares, service disruptions, or walking directions inside interchange stations. Check the latest BMRCL route map before relying on station data.

## Problem

A passenger needs a simple way to find a route between two metro stations and see the stations they will pass. The program represents the metro network as a graph. Stations are vertices; consecutive stations on a line are connected by edges. Interchange stations connect the relevant lines.

## Why a graph and BFS?

A metro network is naturally modeled as a graph because stations connect to neighboring stations, and some stations connect multiple lines. Breadth-First Search (BFS) explores the graph level by level. When every station-to-station connection has equal cost, the first route BFS finds uses the fewest connections.

This program uses an **adjacency matrix**. Each matrix cell stores `0` when there is no direct connection, or a line identifier (`PURPLE_LINE`, `GREEN_LINE`, `YELLOW_LINE`) when two stations are connected. The graph is undirected, so each connection is stored in both directions.

An adjacency list would use less memory for this sparse metro graph, but the matrix keeps this first implementation straightforward to inspect and explain. The matrix is the core graph representation; the BFS queue, visited array, and predecessor array are also implemented directly with C arrays.

## Features

- Lists stations included in the program.
- Finds a fewest-connection route between two station names (case-insensitive).
- Displays each upcoming station and the line for that segment.
- Supports transfers where lines share an interchange station.
- Handles station names containing spaces and reports unknown stations.

## Build and run

Use a C compiler such as GCC or Clang:

```sh
cc -std=c11 -Wall -Wextra -pedantic metro_route_finder.c -o metro_route_finder
./metro_route_finder
```

Choose `1` to list stations, `2` to find a route, or `3` to exit. When prompted, enter the complete station name as printed by option 1.

## Web interface

Open `index.html` in a modern browser, or serve the folder locally:

```sh
python3 -m http.server 8000
```

Then visit `http://localhost:8000`. The browser demo uses a JavaScript copy of the graph and BFS so it runs without a backend. The C program remains the assignment implementation; keep station data in both files aligned.

## Example

For a route from `Madavara` to `Electronic City`, the program follows the Green Line to `Rashtreeya Vidyalaya Road`, then the Yellow Line to Electronic City. The output labels each upcoming station with its line.

## Operations and time complexity

Let `V` be the number of stations. The graph uses an adjacency matrix.

| Operation | Implementation | Time complexity |
|---|---|---:|
| Initialize graph | Add station names and line connections | `O(V^2 + E)` including matrix initialization |
| List stations | Print every station | `O(V)` |
| Find station by name | Linear scan through names | `O(V * L)` where `L` is the maximum name length |
| Add a connection | Set two matrix cells | `O(1)` |
| Find fewest-stop route | BFS scans each vertex's full matrix row | `O(V^2)` |
| Reconstruct and print route | Follow predecessors and print route | `O(V)` plus output |

The adjacency matrix uses `O(V^2)` memory. BFS uses `O(V)` extra memory for its queue, visited flags, predecessors, and returned route.

## Limitations and next improvements

- The current network covers the Purple, Green, and Yellow lines only. It does not include other operational lines or future extensions.
- The program minimizes the number of station connections, not travel time, transfers, or walking distance.
- Line switches at shared stations are represented as adjacent edges; the program does not give platform or transfer-walking instructions.
- Station names and line sequences should be checked against current BMRCL information before submission.
- Add input validation for non-numeric menu entries and long input lines, then add station/connection editing if required by the group.

## Team and submission details

Fill these in before submission:

- Team members and USNs: _add names and USNs_
- Roles: _add each member's role_
- Repository URL: _add the group repository_
- Screenshots / sample run: _add after capturing your own run_

## AI usage

See [AI_LOG.md](AI_LOG.md). Each group member should add their own prompts, review notes, and the changes they made themselves.
