#include <stdio.h>

#define MAX 20
#define INF 99999
#define MAX_RESERVATIONS 20

struct Parking
{
    int id;
    char name[30];
    int vertex;
    int totalSlots;
    int availableSlots;
    float price;
};

struct Reservation
{
    int parkingId;
    int startTime;
    int endTime;
};

int linearSearch(struct Parking parking[], int n, int id)
{
    for (int i = 0; i < n; i++)
    {
        if (parking[i].id == id)
            return i;
    }

    return -1;
}

int findMin(int distance[], int visited[], int n)
{
    int min = INF;
    int minIndex = -1;

    for (int i = 0; i < n; i++)
    {
        if (visited[i] == 0 && distance[i] < min)
        {
            min = distance[i];
            minIndex = i;
        }
    }

    return minIndex;
}

void dijkstra(int graph[MAX][MAX],
              int n,
              int source,
              int distance[],
              int parent[])
{
    int visited[MAX];

    for (int i = 0; i < n; i++)
    {
        distance[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    distance[source] = 0;

    for (int count = 0; count < n - 1; count++)
    {
        int u = findMin(distance, visited, n);

        if (u == -1)
            break;

        visited[u] = 1;

        for (int v = 0; v < n; v++)
        {
            if (graph[u][v] != 0 &&
                visited[v] == 0 &&
                distance[u] != INF &&
                distance[u] + graph[u][v] < distance[v])
            {
                distance[v] =
                    distance[u] + graph[u][v];

                parent[v] = u;
            }
        }
    }
}

void printPath(int parent[],
               int vertex,
               char locations[][30])
{
    if (parent[vertex] == -1)
    {
        printf("%s", locations[vertex]);
        return;
    }

    printPath(parent,
              parent[vertex],
              locations);

    printf(" -> %s", locations[vertex]);
}

int findNearestParking(struct Parking parking[],
                       int parkingCount,
                       int distance[])
{
    int nearest = -1;
    int minDistance = INF;

    for (int i = 0; i < parkingCount; i++)
    {
        int vertex = parking[i].vertex;

        if (parking[i].availableSlots > 0 &&
            distance[vertex] != INF &&
            distance[vertex] < minDistance)
        {
            minDistance = distance[vertex];
            nearest = i;
        }
    }

    return nearest;
}

void viewParking(struct Parking parking[], int n)
{
    printf("\n============================================================\n");
    printf("                     PARKING AREAS\n");
    printf("============================================================\n");

    printf("%-5s %-15s %-10s %-12s %-10s\n",
           "ID",
           "Name",
           "Total",
           "Available",
           "Price");

    printf("------------------------------------------------------------\n");

    for (int i = 0; i < n; i++)
    {
        printf("%-5d %-15s %-10d %-12d Rs. %.2f\n",
               parking[i].id,
               parking[i].name,
               parking[i].totalSlots,
               parking[i].availableSlots,
               parking[i].price);
    }
}

void searchParking(struct Parking parking[], int n)
{
    int id;

    printf("\nEnter Parking ID: ");

    if (scanf("%d", &id) != 1)
    {
        printf("\nInvalid Parking ID.\n");

        while (getchar() != '\n');

        return;
    }

    int index =
        linearSearch(parking, n, id);

    if (index == -1)
    {
        printf("\nParking ID not found.\n");
        return;
    }

    printf("\n========== PARKING DETAILS ==========\n");

    printf("ID              : %d\n",
           parking[index].id);

    printf("Name            : %s\n",
           parking[index].name);

    printf("Total Slots     : %d\n",
           parking[index].totalSlots);

    printf("Available Slots : %d\n",
           parking[index].availableSlots);

    printf("Price           : Rs. %.2f/hour\n",
           parking[index].price);
}

void merge(struct Parking parking[],
           int left,
           int mid,
           int right)
{
    struct Parking temp[MAX];

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right)
    {
        if (parking[i].price <=
            parking[j].price)
        {
            temp[k] = parking[i];
            i++;
        }
        else
        {
            temp[k] = parking[j];
            j++;
        }

        k++;
    }

    while (i <= mid)
    {
        temp[k] = parking[i];
        i++;
        k++;
    }

    while (j <= right)
    {
        temp[k] = parking[j];
        j++;
        k++;
    }

    for (i = left; i <= right; i++)
    {
        parking[i] = temp[i];
    }
}

void mergeSort(struct Parking parking[],
               int left,
               int right)
{
    if (left < right)
    {
        int mid =
            (left + right) / 2;

        mergeSort(parking,
                  left,
                  mid);

        mergeSort(parking,
                  mid + 1,
                  right);

        merge(parking,
              left,
              mid,
              right);
    }
}

void copyParking(struct Parking source[],
                 struct Parking destination[],
                 int n)
{
    for (int i = 0; i < n; i++)
    {
        destination[i] = source[i];
    }
}

void sortParkingByPrice(struct Parking parking[],
                        int n)
{
    struct Parking temp[MAX];

    copyParking(parking,
                temp,
                n);

    mergeSort(temp,
              0,
              n - 1);

    printf("\n========== PARKING SORTED BY PRICE ==========\n");

    viewParking(temp, n);
}

void showNearestParking(struct Parking parking[],
                        int parkingCount,
                        int distance[],
                        int parent[],
                        char locations[][30])
{
    int nearest =
        findNearestParking(parking,
                           parkingCount,
                           distance);

    if (nearest == -1)
    {
        printf("\nNo reachable parking with free slots found.\n");
        return;
    }

    int destination =
        parking[nearest].vertex;

    printf("\n================================================\n");
    printf("             RECOMMENDED PARKING\n");
    printf("================================================\n");

    printf("Parking           : %s\n",
           parking[nearest].name);

    printf("Available Slots   : %d\n",
           parking[nearest].availableSlots);

    printf("Price             : Rs. %.2f/hour\n",
           parking[nearest].price);

    printf("Shortest Distance : %d km\n",
           distance[destination]);

    printf("Shortest Route    : ");

    printPath(parent,
              destination,
              locations);

    printf("\n");
}

int hasConflict(struct Reservation reservations[],
                int reservationCount,
                int parkingId,
                int startTime,
                int endTime)
{
    for (int i = 0;
         i < reservationCount;
         i++)
    {
        if (reservations[i].parkingId ==
            parkingId)
        {
            if (startTime <
                    reservations[i].endTime &&
                endTime >
                    reservations[i].startTime)
            {
                return 1;
            }
        }
    }

    return 0;
}

void reserveParking(struct Parking parking[],
                    int parkingCount,
                    int distance[],
                    struct Reservation reservations[],
                    int *reservationCount)
{
    if (*reservationCount >=
        MAX_RESERVATIONS)
    {
        printf("\nReservation limit reached.\n");
        return;
    }

    int nearest =
        findNearestParking(parking,
                           parkingCount,
                           distance);

    if (nearest == -1)
    {
        printf("\nNo parking space is currently available.\n");
        return;
    }

    int startTime;
    int endTime;

    printf("\nRecommended Parking: %s\n",
           parking[nearest].name);

    printf("Enter start time (0-23): ");

    if (scanf("%d", &startTime) != 1)
    {
        printf("\nInvalid time.\n");

        while (getchar() != '\n');

        return;
    }

    printf("Enter end time (1-24): ");

    if (scanf("%d", &endTime) != 1)
    {
        printf("\nInvalid time.\n");

        while (getchar() != '\n');

        return;
    }

    if (startTime < 0 ||
        startTime > 23 ||
        endTime < 1 ||
        endTime > 24 ||
        startTime >= endTime)
    {
        printf("\nInvalid reservation time.\n");
        return;
    }

    int parkingId =
        parking[nearest].id;

    if (hasConflict(reservations,
                    *reservationCount,
                    parkingId,
                    startTime,
                    endTime))
    {
        printf("\nReservation conflict for the selected time slot.\n");
        return;
    }

    reservations[*reservationCount].parkingId =
        parkingId;

    reservations[*reservationCount].startTime =
        startTime;

    reservations[*reservationCount].endTime =
        endTime;

    (*reservationCount)++;

    printf("\n========== RESERVATION SUCCESSFUL ==========\n");

    printf("Parking   : %s\n",
           parking[nearest].name);

    printf("Time Slot : %02d:00 - %02d:00\n",
           startTime,
           endTime);
}

void viewReservations(struct Parking parking[],
                      int parkingCount,
                      struct Reservation reservations[],
                      int reservationCount)
{
    if (reservationCount == 0)
    {
        printf("\nNo reservations found.\n");
        return;
    }

    printf("\n========== RESERVATIONS ==========\n");

    for (int i = 0;
         i < reservationCount;
         i++)
    {
        int index =
            linearSearch(parking,
                         parkingCount,
                         reservations[i].parkingId);

        if (index != -1)
        {
            printf("%d. %s : %02d:00 - %02d:00\n",
                   i + 1,
                   parking[index].name,
                   reservations[i].startTime,
                   reservations[i].endTime);
        }
    }
}

void cancelReservation(struct Parking parking[],
                       int parkingCount,
                       struct Reservation reservations[],
                       int *reservationCount)
{
    if (*reservationCount == 0)
    {
        printf("\nNo reservations available to cancel.\n");
        return;
    }

    viewReservations(parking,
                     parkingCount,
                     reservations,
                     *reservationCount);

    int number;

    printf("\nEnter reservation number to cancel: ");

    if (scanf("%d", &number) != 1)
    {
        printf("\nInvalid input.\n");

        while (getchar() != '\n');

        return;
    }

    if (number < 1 ||
        number > *reservationCount)
    {
        printf("\nInvalid reservation number.\n");
        return;
    }

    int index = number - 1;

    int parkingIndex =
        linearSearch(parking,
                     parkingCount,
                     reservations[index].parkingId);

    if (parkingIndex != -1)
    {
        printf("\nReservation for %s (%02d:00 - %02d:00) cancelled successfully.\n",
               parking[parkingIndex].name,
               reservations[index].startTime,
               reservations[index].endTime);
    }

    for (int i = index;
         i < *reservationCount - 1;
         i++)
    {
        reservations[i] =
            reservations[i + 1];
    }

    (*reservationCount)--;
}

void sortReservationsByEndTime(
    struct Reservation temp[],
    int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0;
             j < n - i - 1;
             j++)
        {
            if (temp[j].endTime >
                temp[j + 1].endTime)
            {
                struct Reservation swap =
                    temp[j];

                temp[j] =
                    temp[j + 1];

                temp[j + 1] =
                    swap;
            }
        }
    }
}

void activitySelection(
    struct Parking parking[],
    int parkingCount,
    struct Reservation reservations[],
    int reservationCount)
{
    if (reservationCount == 0)
    {
        printf("\nNo reservations available for scheduling.\n");
        return;
    }

    int parkingId;

    printf("\nEnter Parking ID for schedule: ");

    if (scanf("%d", &parkingId) != 1)
    {
        printf("\nInvalid Parking ID.\n");

        while (getchar() != '\n');

        return;
    }

    int parkingIndex =
        linearSearch(parking,
                     parkingCount,
                     parkingId);

    if (parkingIndex == -1)
    {
        printf("\nParking ID not found.\n");
        return;
    }

    struct Reservation temp[MAX_RESERVATIONS];

    int count = 0;

    for (int i = 0;
         i < reservationCount;
         i++)
    {
        if (reservations[i].parkingId ==
            parkingId)
        {
            temp[count] =
                reservations[i];

            count++;
        }
    }

    if (count == 0)
    {
        printf("\nNo reservations found for %s.\n",
               parking[parkingIndex].name);

        return;
    }

    sortReservationsByEndTime(temp,
                              count);

    printf("\n============================================\n");
    printf("       RESERVATION SCHEDULE - %s\n",
           parking[parkingIndex].name);
    printf("============================================\n");

    int selected = 0;
    int lastEndTime = -1;

    for (int i = 0; i < count; i++)
    {
        if (temp[i].startTime >=
            lastEndTime)
        {
            printf("%02d:00 - %02d:00\n",
                   temp[i].startTime,
                   temp[i].endTime);

            lastEndTime =
                temp[i].endTime;

            selected++;
        }
    }

    printf("\nTotal Selected Reservations: %d\n",
           selected);
}

int main()
{
    int n = 6;
    int parkingCount = 3;
    int source = 0;

    char locations[6][30] =
    {
        "Main Gate",
        "Academic Block",
        "Library",
        "Parking A",
        "Parking B",
        "Parking C"
    };

    int graph[MAX][MAX] =
    {
        {0, 2, 5, 0, 0, 0},
        {2, 0, 1, 4, 0, 7},
        {5, 1, 0, 3, 2, 4},
        {0, 4, 3, 0, 3, 0},
        {0, 0, 2, 3, 0, 2},
        {0, 7, 4, 0, 2, 0}
    };

    struct Parking parking[3] =
    {
        {1, "Parking A", 3, 20, 5, 30},
        {2, "Parking B", 4, 15, 3, 20},
        {3, "Parking C", 5, 25, 8, 40}
    };

    struct Reservation
        reservations[MAX_RESERVATIONS];

    int reservationCount = 0;

    int distance[MAX];
    int parent[MAX];

    int choice;

    dijkstra(graph,
             n,
             source,
             distance,
             parent);

    do
    {
        printf("\n\n================================================\n");
        printf("       SMART PARKING ALLOCATION SYSTEM\n");
        printf("================================================\n");

        printf("1. View All Parking Areas\n");
        printf("2. Search Parking\n");
        printf("3. Find Nearest Available Parking\n");
        printf("4. Reserve Parking\n");
        printf("5. View Reservations\n");
        printf("6. Cancel Reservation\n");
        printf("7. View Reservation Schedule\n");
        printf("8. Sort Parking by Price\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input. Enter a number.\n");

            while (getchar() != '\n');

            choice = -1;

            continue;
        }

        switch (choice)
        {
            case 1:

                viewParking(parking,
                            parkingCount);

                break;

            case 2:

                searchParking(parking,
                              parkingCount);

                break;

            case 3:

                showNearestParking(
                    parking,
                    parkingCount,
                    distance,
                    parent,
                    locations);

                break;

            case 4:

                reserveParking(
                    parking,
                    parkingCount,
                    distance,
                    reservations,
                    &reservationCount);

                break;

            case 5:

                viewReservations(
                    parking,
                    parkingCount,
                    reservations,
                    reservationCount);

                break;

            case 6:

                cancelReservation(
                    parking,
                    parkingCount,
                    reservations,
                    &reservationCount);

                break;

            case 7:

                activitySelection(
                    parking,
                    parkingCount,
                    reservations,
                    reservationCount);

                break;

            case 8:

                sortParkingByPrice(
                    parking,
                    parkingCount);

                break;

            case 0:

                printf("\nThank you for using Smart Parking.\n");

                break;

            default:

                printf("\nInvalid choice. Select 0 to 8.\n");
        }

    } while (choice != 0);

    return 0;
} 
