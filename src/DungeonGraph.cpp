#include "DungeonGraph.h"
#include <queue>
#include <algorithm>

DungeonGraph::DungeonGraph()
{
    addRoom("Entrance",
            "You stand at the entrance of the dungeon.");

    addRoom("Great Hall",
            "A large hall with towering ceilings.");

    addRoom("Armory",
            "Racks of old weapons line the walls.");

    addRoom("Barracks",
            "Former quarters for soldiers.");

    addRoom("Courtyard",
            "An open courtyard surrounded by stone.");

    addRoom("Library",
            "Dusty shelves filled with ancient books.");

    addRoom("Kitchen",
            "Old cooking equipment fills the room.");

    addRoom("Cellar",
            "A damp cellar with a musty smell.");

    addRoom("Tower",
            "A tall tower overlooking the dungeon.");

    addRoom("Crypt",
            "Dark tombs line the walls.");

    addRoom("Vault",
            "A heavily reinforced treasure vault.");

    addRoom("Exit",
            "The way out of the dungeon.");

    
    getRoom("Entrance")->items.push_back("Torch");
    getRoom("Kitchen")->items.push_back("Rusty Key");
    getRoom("Armory")->items.push_back("Sword");
    getRoom("Armory")->items.push_back("Shield");
    getRoom("Library")->items.push_back("Health Potion");
    getRoom("Tower")->items.push_back("Ancient Map");
    getRoom("Crypt")->items.push_back("Gold Coins");
    getRoom("Vault")->items.push_back("Treasure");

    connectRooms("Entrance", "Great Hall");
    connectRooms("Entrance", "Armory");

    connectRooms("Armory", "Barracks");

    connectRooms("Barracks", "Courtyard");

    connectRooms("Great Hall", "Courtyard");
    connectRooms("Great Hall", "Library");
    connectRooms("Great Hall", "Kitchen");

    connectRooms("Library", "Tower");

    connectRooms("Kitchen", "Cellar");

    connectRooms("Cellar", "Crypt");

    connectRooms("Tower", "Vault");

    connectRooms("Courtyard", "Vault");

    connectRooms("Crypt", "Vault");

    connectRooms("Vault", "Exit");
}

void DungeonGraph::addRoom(const std::string& name,
                           const std::string& description)
{
    Room room;

    room.name = name;
    room.description = description;

    rooms.push_back(room);

    adjacencyList.push_back(std::vector<int>());
}

int DungeonGraph::findRoomIndex(const std::string& name)
{
    for (size_t i = 0; i < rooms.size(); i++)
    {
        if (rooms[i].name == name)
        {
            return static_cast<int>(i);
        }
    }

    return -1;
}

void DungeonGraph::connectRooms(const std::string& roomA,
                                const std::string& roomB)
{
    int indexA = findRoomIndex(roomA);
    int indexB = findRoomIndex(roomB);

    if (indexA == -1 || indexB == -1)
    {
        return;
    }

    adjacencyList[indexA].push_back(indexB);
    adjacencyList[indexB].push_back(indexA);
}

Room* DungeonGraph::getRoom(const std::string& name)
{
    int index = findRoomIndex(name);

    if (index == -1)
    {
        return nullptr;
    }

    return &rooms[index];
}

bool DungeonGraph::areConnected(const std::string& roomA,
                                const std::string& roomB)
{
    int indexA = findRoomIndex(roomA);
    int indexB = findRoomIndex(roomB);

    if (indexA == -1 || indexB == -1)
    {
        return false;
    }

    for (int neighbor : adjacencyList[indexA])
    {
        if (neighbor == indexB)
        {
            return true;
        }
    }

    return false;
}

std::vector<Room*> DungeonGraph::getNeighbors(
    const std::string& roomName)
{
    std::vector<Room*> neighbors;

    int index = findRoomIndex(roomName);

    if (index == -1)
    {
        return neighbors;
    }

    for (int neighborIndex : adjacencyList[index])
    {
        neighbors.push_back(&rooms[neighborIndex]);
    }

    return neighbors;
}


std::vector<Room*> DungeonGraph::shortestPath(
    const std::string& startRoom,
    const std::string& endRoom)
{
    std::vector<Room*> path;

    int start = findRoomIndex(startRoom);
    int destination = findRoomIndex(endRoom);

    // Make sure both rooms exist
    if (start == -1 || destination == -1)
    {
        return path;
    }

    // Track which rooms have been visited
    std::vector<bool> visited(rooms.size(), false);

    // Track the parent of each room
    std::vector<int> parent(rooms.size(), -1);

    // Queue stores the rooms we still need to explore
    std::queue<int> q;

    // Begin BFS at the starting room
    visited[start] = true;
    q.push(start);

    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        // We found the destination
        if (current == destination)
        {
            break;
        }

        // Explore all neighboring rooms
        for (int neighbor : adjacencyList[current])
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;

                // Remember where this room came from
                parent[neighbor] = current;

                q.push(neighbor);
            }
        }
    }

    // No path exists
    if (!visited[destination])
    {
        return path;
    }

    // Reconstruct the path from destination to start
    int current = destination;

    while (current != -1)
    {
        path.push_back(&rooms[current]);
        current = parent[current];
    }

    // Reverse so the path goes start -> destination
    std::reverse(path.begin(), path.end());

    return path;
}


Room* DungeonGraph::getNextStep(
    const std::string& startRoom,
    const std::string& endRoom)
{
    std::vector<Room*> path = shortestPath(
        startRoom, endRoom);

    // No path or already in the destination room
    if (path.size() < 2)
    {
        return nullptr;
    }

    // Return only the next room, not the entire path
    return path[1];
}
