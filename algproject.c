#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define MAX 10
#define INF 99999
#define MAX_SEATS 40

char cities[MAX][30] = {
    "Dhaka", "Chattogram", "Sylhet", "Rajshahi", "Khulna",
    "Barishal", "Rangpur", "Mymensingh", "Cumilla", "Gazipur"};

int graph[MAX][MAX] = {
    {0, 240, INF, INF, INF, INF, INF, 120, 100, 40},
    {240, 0, 330, INF, INF, INF, INF, INF, 120, INF},
    {INF, 330, 0, INF, INF, INF, INF, INF, INF, INF},
    {INF, INF, INF, 0, 260, INF, 300, INF, INF, INF},
    {INF, INF, INF, 260, 0, 180, INF, INF, INF, INF},
    {INF, INF, INF, INF, 180, 0, INF, INF, INF, INF},
    {INF, INF, INF, 300, INF, INF, 0, 200, INF, INF},
    {120, INF, INF, INF, INF, INF, 200, 0, INF, 70},
    {100, 120, INF, INF, INF, INF, INF, INF, 0, 60},
    {40, INF, INF, INF, INF, INF, INF, 70, 60, 0}};

int seats[MAX][MAX];

int ticketCounter = 1000;

typedef struct
{
    int ticketID;
    char from[30];
    char to[30];
    int actualDistance;
    int shortestDistance;
    int tickets;
    int fare;
    char date[50];
    int seatsLeft;
} Booking;

Booking bookings[100];
int bookingCount = 0;

void initSeats()
{
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++)
            seats[i][j] = (graph[i][j] != INF && i != j) ? MAX_SEATS : 0;
}
void showCitiesWithConnections()
{
    printf("\n");
    printf("============================================================\n");
    printf("           CITIES & CONNECTIONS                            \n");
    printf("============================================================\n");

    for (int i = 0; i < MAX; i++)
    {
        printf("\n[%d] %s\n", i, cities[i]);
        printf("    Connected to: ");

        int hasConnection = 0;
        for (int j = 0; j < MAX; j++)
        {
            if (graph[i][j] != INF && graph[i][j] != 0 && i != j)
            {
                if (hasConnection)
                    printf(", ");
                printf("%s (%d km)", cities[j], graph[i][j]);
                hasConnection = 1;
            }
        }

        if (!hasConnection)
        {
            printf("No direct connections");
        }
        printf("\n");
    }
    printf("\n");
}
void showConnectedRoutes()
{
    printf("\n");
    printf("============================================================\n");
    printf("           CONNECTED BUS ROUTES                            \n");
    printf("============================================================\n");

    int routeCount = 0;
    for (int i = 0; i < MAX; i++)
    {
        for (int j = i + 1; j < MAX; j++)
        {
            if (graph[i][j] != INF && graph[i][j] != 0)
            {
                printf("\n[Route %d] %s <--> %s\n", ++routeCount, cities[i], cities[j]);
                printf("    Actual Distance: %d km\n", graph[i][j]);
                printf("    Available Seats: %d\n", seats[i][j]);
                printf("    Fare per km: 10 BDT\n");
            }
        }
    }

    if (routeCount == 0)
    {
        printf("\nNo bus routes available!\n");
    }
    printf("\n");
}

int dijkstra(int src, int dest, int *path, int *pathLength)
{
    int dist[MAX], visited[MAX] = {0};
    int parent[MAX];

    for (int i = 0; i < MAX; i++)
    {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int c = 0; c < MAX - 1; c++)
    {
        int min = INF, u = -1;
        for (int i = 0; i < MAX; i++)
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }

        if (u == -1)
            break;
        visited[u] = 1;

        for (int v = 0; v < MAX; v++)
            if (!visited[v] && graph[u][v] != INF &&
                dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
    }
    if (dist[dest] != INF && path != NULL)
    {
        int tempPath[MAX];
        int count = 0;
        int current = dest;

        while (current != -1)
        {
            tempPath[count++] = current;
            current = parent[current];
        }

        for (int i = 0; i < count; i++)
        {
            path[i] = tempPath[count - 1 - i];
        }
        *pathLength = count;
    }

    return dist[dest];
}

void showShortestPath()
{
    int src, dest;

    printf("\n");
    printf("============================================================\n");
    printf("      SHORTEST PATH USING DIJKSTRA ALGORITHM               \n");
    printf("============================================================\n");

    showCitiesWithConnections();

    printf("\nEnter source city index (0-%d): ", MAX - 1);
    scanf("%d", &src);
    printf("Enter destination city index (0-%d): ", MAX - 1);
    scanf("%d", &dest);

    if (src < 0 || src >= MAX || dest < 0 || dest >= MAX)
    {
        printf("\nInvalid city index!\n");
        return;
    }

    if (src == dest)
    {
        printf("\nSource and destination are the same. Distance: 0 km\n");
        return;
    }

    int path[MAX], pathLength;
    int shortestDist = dijkstra(src, dest, path, &pathLength);

    if (shortestDist == INF)
    {
        printf("\nNo path exists between %s and %s!\n", cities[src], cities[dest]);
        return;
    }

    printf("\n============================================================\n");
    printf("                SHORTEST PATH RESULT                        \n");
    printf("============================================================\n");
    printf("\nFrom: %s", cities[src]);
    printf("\nTo: %s", cities[dest]);
    printf("\nShortest Distance: %d km\n", shortestDist);

    printf("\nRoute Path:\n");
    printf("   ");
    for (int i = 0; i < pathLength; i++)
    {
        printf("%s", cities[path[i]]);
        if (i < pathLength - 1)
        {
            printf(" -> ");
        }
    }

    printf("\n\nRoute Breakdown:\n");
    for (int i = 0; i < pathLength - 1; i++)
    {
        int u = path[i];
        int v = path[i + 1];
        printf("   %s -> %s : %d km\n", cities[u], cities[v], graph[u][v]);
    }
    printf("\n");
}

int calculateFare(int distance, int tickets)
{
    int baseFare = 10;
    int totalFare = distance * baseFare * tickets;

    if (tickets >= 5)
    {
        totalFare = totalFare * 0.9;
    }

    return totalFare;
}

void showReceipt(char from[], char to[], int actualDist, int shortestDist,
                 int tickets, int fare, int seatsLeft)
{
    printf("\n");
    printf("============================================================\n");
    printf("                  BUS TICKET RECEIPT                       \n");
    printf("============================================================\n");
    printf("Ticket ID:     %d\n", ticketCounter + 1);
    printf("From:          %s\n", from);
    printf("To:            %s\n", to);
    printf("------------------------------------------------------------\n");
    printf("ACTUAL DISTANCE: %d km\n", actualDist);
    printf("SHORTEST DISTANCE: %d km\n", shortestDist);
    printf("------------------------------------------------------------\n");
    printf("Tickets:       %d\n", tickets);
    if (tickets >= 5)
    {
        printf("Discount:      10%% for group booking\n");
    }
    printf("Total Fare:    %d BDT\n", fare);
    printf("------------------------------------------------------------\n");
    printf("Seats Left:    %d\n", seatsLeft);
    printf("============================================================\n");
    printf("\nPayment Successful! Thank you for traveling with us!\n");
}

void addToHistory(int ticketID, char from[], char to[], int actualDist,
                  int shortestDist, int tickets, int fare, int seatsLeft)
{
    bookings[bookingCount].ticketID = ticketID;
    strcpy(bookings[bookingCount].from, from);
    strcpy(bookings[bookingCount].to, to);
    bookings[bookingCount].actualDistance = actualDist;
    bookings[bookingCount].shortestDistance = shortestDist;
    bookings[bookingCount].tickets = tickets;
    bookings[bookingCount].fare = fare;
    bookings[bookingCount].seatsLeft = seatsLeft;

    time_t t;
    time(&t);
    strcpy(bookings[bookingCount].date, ctime(&t));

    bookingCount++;
}

void viewBookingHistory()
{
    if (bookingCount == 0)
    {
        printf("\n");
        printf("============================================================\n");
        printf("                  BOOKING HISTORY                           \n");
        printf("============================================================\n");
        printf("\nNo booking history found!\n");
        return;
    }

    printf("\n");
    printf("============================================================\n");
    printf("                  BOOKING HISTORY                           \n");
    printf("============================================================\n");

    for (int i = 0; i < bookingCount; i++)
    {
        printf("\n------------------------------------------------------------\n");
        printf("Booking #%d\n", i + 1);
        printf("------------------------------------------------------------\n");
        printf("Ticket ID:     %d\n", bookings[i].ticketID);
        printf("Date:          %s", bookings[i].date);
        printf("From:          %s\n", bookings[i].from);
        printf("To:            %s\n", bookings[i].to);
        printf("Actual Distance: %d km\n", bookings[i].actualDistance);
        printf("Shortest Distance: %d km\n", bookings[i].shortestDistance);
        printf("Tickets:       %d\n", bookings[i].tickets);
        printf("Total Fare:    %d BDT\n", bookings[i].fare);
        printf("Seats Left After: %d\n", bookings[i].seatsLeft);
        if (bookings[i].tickets >= 5)
        {
            printf("Discount:      10%% applied\n");
        }
    }
    printf("\n============================================================\n");
    printf("Total Bookings: %d\n", bookingCount);
}
void bookTicket()
{
    int src, dest, tickets;

    printf("\n");
    printf("============================================================\n");
    printf("                  BOOK BUS TICKET                          \n");
    printf("============================================================\n");

    showCitiesWithConnections();

    printf("\nEnter source city index (0-%d): ", MAX - 1);
    scanf("%d", &src);
    printf("Enter destination city index (0-%d): ", MAX - 1);
    scanf("%d", &dest);

    if (src < 0 || src >= MAX || dest < 0 || dest >= MAX)
    {
        printf("\nInvalid city index!\n");
        return;
    }

    if (src == dest)
    {
        printf("\nSource and destination cannot be the same!\n");
        return;
    }
    int actualDistance = graph[src][dest];

    if (actualDistance == INF)
    {
        printf("\nNo direct bus connection between %s and %s!\n", cities[src], cities[dest]);
        printf("Please check the shortest path option to find a route via other cities.\n");
        return;
    }

    int path[MAX], pathLength;
    int shortestDistance = dijkstra(src, dest, path, &pathLength);

    printf("\n============================================================\n");
    printf("                  ROUTE INFORMATION                         \n");
    printf("============================================================\n");
    printf("\nFrom: %s", cities[src]);
    printf("\nTo: %s", cities[dest]);
    printf("\nACTUAL DIRECT DISTANCE: %d km", actualDistance);
    printf("\nSHORTEST POSSIBLE DISTANCE: %d km", shortestDistance);

    if (shortestDistance < actualDistance)
    {
        printf("\nNote: There's a shorter route available via other cities!");
    }
    else if (shortestDistance == actualDistance)
    {
        printf("\nThis is already the shortest route!");
    }

    printf("\nAvailable seats on direct route: %d\n", seats[src][dest]);

    printf("\nNumber of tickets: ");
    scanf("%d", &tickets);

    if (tickets <= 0)
    {
        printf("Invalid number of tickets!\n");
        return;
    }

    if (tickets <= seats[src][dest])
    {
        int fare = calculateFare(actualDistance, tickets);

        printf("\n============================================================\n");
        printf("                  BOOKING SUMMARY                           \n");
        printf("============================================================\n");
        printf("Total Fare: %d BDT\n", fare);
        printf("Confirm booking? (1 for Yes / 0 for No): ");

        int confirm;
        scanf("%d", &confirm);

        if (confirm == 1)
        {
            seats[src][dest] -= tickets;
            ticketCounter++;

            showReceipt(cities[src], cities[dest], actualDistance, shortestDistance,
                        tickets, fare, seats[src][dest]);
            addToHistory(ticketCounter, cities[src], cities[dest], actualDistance,
                         shortestDistance, tickets, fare, seats[src][dest]);
        }
        else
        {
            printf("\nBooking cancelled.\n");
        }
    }
    else
    {
        printf("\nNot enough seats available! Only %d seats available.\n", seats[src][dest]);
    }
}

int main()
{
    int choice;
    initSeats();

    printf("\n");
    printf("============================================================\n");
    printf("                                                            \n");
    printf("       WELCOME TO BUS ROUTE MANAGEMENT SYSTEM               \n");
    printf("                                                            \n");
    printf("============================================================\n");

    while (1)
    {
        printf("\n------------------------------------------------------------\n");
        printf("                      MAIN MENU                             \n");
        printf("------------------------------------------------------------\n");
        printf("  1. Show Cities with Connected Cities                      \n");
        printf("  2. Show All Connected Bus Routes                          \n");
        printf("  3. Book Ticket (Shows Actual & Shortest Distance)         \n");
        printf("  4. Show Shortest Path using Dijkstra Algorithm            \n");
        printf("  5. View Booking History                                   \n");
        printf("  0. Exit                                                   \n");
        printf("------------------------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            showCitiesWithConnections();
            break;
        case 2:
            showConnectedRoutes();
            break;
        case 3:
            bookTicket();
            break;
        case 4:
            showShortestPath();
            break;
        case 5:
            viewBookingHistory();
            break;
        case 0:
            printf("\n============================================================\n");
            printf("  Thank you for using Bus Route Management System!        \n");
            printf("                    Goodbye!                               \n");
            printf("============================================================\n");
            return 0;
        default:
            printf("\nInvalid choice! Please enter a number between 0-5.\n");
        }
    }
    return 0;
}
