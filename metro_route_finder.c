#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
 * Bengaluru (Namma) Metro Route Finder
 * Graph: adjacency matrix; each station is a vertex, and each direct ride is
 * an edge labelled with its metro line. BFS finds the route with fewest stops.
 * "Upcoming station" means the next station along the computed route; this
 * program does not provide live train positions or arrival predictions.
 */

#define MAX_STATIONS 90
#define NAME_LENGTH 80
#define NO_LINE 0
#define PURPLE_LINE 1
#define GREEN_LINE 2
#define YELLOW_LINE 3

typedef struct {
    char names[MAX_STATIONS][NAME_LENGTH];
    int connections[MAX_STATIONS][MAX_STATIONS];
    int station_count;
} MetroGraph;

const char *line_name(int line) {
    if (line == PURPLE_LINE) return "Purple Line";
    if (line == GREEN_LINE) return "Green Line";
    if (line == YELLOW_LINE) return "Yellow Line";
    return "Unknown Line";
}

void add_connection(MetroGraph *graph, int a, int b, int line) {
    graph->connections[a][b] = line;
    graph->connections[b][a] = line;
}

int find_station(const MetroGraph *graph, const char *name);

void initialize_graph(MetroGraph *graph) {
    
    const char *purple[] = {
        "Whitefield (Kadugodi)", "Hopefarm Channasandra", "Kadugodi Tree Park",
        "Pattandur Agrahara", "Sri Sathya Sai Hospital", "Nallurhalli",
        "Kundalahalli", "Seetharamapalya", "Hoodi", "Garudacharpalya",
        "Singayyanapalya", "Krishnarajapura", "Benniganahalli",
        "Baiyappanahalli", "Swami Vivekananda Road", "Indiranagar",
        "Halasuru", "Trinity", "Mahatma Gandhi Road", "Cubbon Park",
        "Dr. B. R. Ambedkar Station, Vidhana Soudha",
        "Sir M. Visvesvaraya Station, Central College",
        "Nadaprabhu Kempegowda Station, Majestic",
        "Krantivira Sangolli Rayanna Railway Station", "Magadi Road",
        "Sri Balagangadharanatha Swamiji Station, Hosahalli", "Vijayanagar",
        "Attiguppe", "Deepanjali Nagar", "Mysuru Road",
        "Pantharapalya - Nayandahalli", "Rajarajeshwari Nagar",
        "Jnanabharathi", "Pattanagere", "Kengeri Bus Terminal", "Kengeri",
        "Challaghatta"
    };
    const char *green[] = {
        "Madavara", "Chikkabidarakallu", "Manjunathanagara", "Nagasandra",
        "Dasarahalli", "Jalahalli", "Peenya Industry", "Peenya",
        "Goraguntepalya", "Yeshwanthpur", "Sandal Soap Factory",
        "Mahalakshmi", "Rajajinagar", "Mahakavi Kuvempu Road", "Srirampura",
        "Mantri Square Sampige Road",
        "Nadaprabhu Kempegowda Station, Majestic", "Chickpete",
        "Krishna Rajendra Market", "National College", "Lalbagh",
        "Southend Circle", "Jayanagar", "Rashtreeya Vidyalaya Road",
        "Banashankari", "Jaya Prakash Nagar", "Yelachenahalli",
        "Konanakunte Cross", "Doddakallasandra", "Vajarahalli",
        "Thalaghattapura", "Silk Institute"
    };
    const char *yellow[] = {
        "Rashtreeya Vidyalaya Road", "Ragigudda", "Jayadeva Hospital",
        "BTM Layout", "Central Silk Board", "Bommanahalli", "Hongasandra",
        "Kudlu Gate", "Singasandra", "Hosa Road", "Beratena Agrahara",
        "Electronic City", "Infosys Foundation Konappana Agrahara",
        "Huskur Road", "Biocon Hebbagodi", "Delta Electronics Bommasandra"
    };
    int purple_ids[sizeof(purple) / sizeof(purple[0])];
    int green_ids[sizeof(green) / sizeof(green[0])];
    int yellow_ids[sizeof(yellow) / sizeof(yellow[0])];
    int i;

    graph->station_count = 0;
    memset(graph->connections, 0, sizeof(graph->connections));

    /* Add each line's stations; Majestic and RV Road are shared interchanges. */
    for (i = 0; i < (int)(sizeof(purple) / sizeof(purple[0])); i++) {
        purple_ids[i] = graph->station_count;
        snprintf(graph->names[graph->station_count++], NAME_LENGTH, "%s", purple[i]);
    }
    for (i = 0; i < (int)(sizeof(green) / sizeof(green[0])); i++) {
        int existing = find_station(graph, green[i]);
        if (existing >= 0) {
            green_ids[i] = existing;
        } else {
            green_ids[i] = graph->station_count;
            snprintf(graph->names[graph->station_count++], NAME_LENGTH, "%s", green[i]);
        }
    }
    for (i = 0; i < (int)(sizeof(yellow) / sizeof(yellow[0])); i++) {
        int existing = find_station(graph, yellow[i]);
        if (existing >= 0) {
            yellow_ids[i] = existing;
        } else {
            yellow_ids[i] = graph->station_count;
            snprintf(graph->names[graph->station_count++], NAME_LENGTH, "%s", yellow[i]);
        }
    }
    for (i = 0; i < (int)(sizeof(purple_ids) / sizeof(purple_ids[0])) - 1; i++) {
        add_connection(graph, purple_ids[i], purple_ids[i + 1], PURPLE_LINE);
    }
    for (i = 0; i < (int)(sizeof(green_ids) / sizeof(green_ids[0])) - 1; i++) {
        add_connection(graph, green_ids[i], green_ids[i + 1], GREEN_LINE);
    }
    for (i = 0; i < (int)(sizeof(yellow_ids) / sizeof(yellow_ids[0])) - 1; i++) {
        add_connection(graph, yellow_ids[i], yellow_ids[i + 1], YELLOW_LINE);
    }
}

int same_name(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int find_station(const MetroGraph *graph, const char *name) {
    int i;
    for (i = 0; i < graph->station_count; i++) {
        if (same_name(graph->names[i], name)) return i;
    }
    return -1;
}

void print_stations(const MetroGraph *graph) {
    int i;
    printf("\nBengaluru Metro stations in this program:\n");
    for (i = 0; i < graph->station_count; i++) {
        printf("  %s\n", graph->names[i]);
    }
}

int shortest_route(const MetroGraph *graph, int start, int destination,
                   int route[MAX_STATIONS], int *route_length) {
    int queue[MAX_STATIONS], visited[MAX_STATIONS] = {0};
    int previous[MAX_STATIONS];
    int front = 0, rear = 0, i, current, count;

    for (i = 0; i < graph->station_count; i++) previous[i] = -1;
    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        current = queue[front++];
        if (current == destination) break;
        for (i = 0; i < graph->station_count; i++) {
            if (graph->connections[current][i] != NO_LINE && !visited[i]) {
                visited[i] = 1;
                previous[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if (!visited[destination]) return 0;
    count = 0;
    for (current = destination; current != -1; current = previous[current]) {
        route[count++] = current;
    }
    for (i = 0; i < count / 2; i++) {
        int temp = route[i];
        route[i] = route[count - 1 - i];
        route[count - 1 - i] = temp;
    }
    *route_length = count;
    return 1;
}

void find_and_print_route(const MetroGraph *graph) {
    char from[NAME_LENGTH], to[NAME_LENGTH];
    int start, destination, route[MAX_STATIONS], route_length, i;

    printf("\nEnter starting station: ");
    if (scanf(" %79[^\n]", from) != 1) return;
    printf("Enter destination station: ");
    if (scanf(" %79[^\n]", to) != 1) return;

    start = find_station(graph, from);
    destination = find_station(graph, to);
    if (start < 0 || destination < 0) {
        printf("Station not found. Use a station name from the list.\n");
        return;
    }
    if (!shortest_route(graph, start, destination, route, &route_length)) {
        printf("No route found in the network.\n");
        return;
    }

    printf("\nFewest-stop route: %d connection%s\n", route_length - 1,
           route_length == 2 ? "" : "s");
    printf("Start at: %s\n", graph->names[route[0]]);
    if (route_length == 1) {
        printf("You are already at your destination.\n");
        return;
    }
    for (i = 1; i < route_length; i++) {
        int line = graph->connections[route[i - 1]][route[i]];
        printf("Upcoming station: %s  (%s)\n", graph->names[route[i]],
               line_name(line));
    }
    printf("Destination reached: %s\n", graph->names[route[route_length - 1]]);
}

int main(void) {
    MetroGraph graph;
    int choice;
    initialize_graph(&graph);

    printf("Bengaluru Metro Route Finder (Purple, Green and Yellow lines)\n");
    while (1) {
        printf("\n1. List stations\n2. Find route / upcoming stations\n3. Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter 1, 2, or 3.\n");
            return 1;
        }
        if (choice == 1) print_stations(&graph);
        else if (choice == 2) find_and_print_route(&graph);
        else if (choice == 3) {
            printf("Goodbye!\n");
            return 0;
        } else printf("Choose 1, 2, or 3.\n");
    }
}
