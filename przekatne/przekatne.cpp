#include <iostream>
#include <bitset>
#include <vector>
#include <cstdio>
#include <cstring>

using namespace std;

const int MAX_V = 1000; // Maximum number of vertices
const size_t BUFFER_SIZE = 63749960;

char buffer[BUFFER_SIZE];
char* buffer_p = buffer;
char* buffer_end = buffer;

int adj_matrix[MAX_V][MAX_V]; // Adjacency matrix

void fill_buffer();
int next_int();
void fill_adjacency_matrix(int vertices, int faces);
int count_paths(int vertices);

int main()
{
	fill_buffer();
	
	// Get the number of test cases
	int t = next_int();

	while (t--)
	{
		// Get the number of vertices and faces
		int v = next_int();
		int f = next_int();

		// Fill the adjacency matrix
		fill_adjacency_matrix(v, f);

		// Multiply adjacency matrix by itself and count paths of length 2
		int numOfPaths = count_paths(v);
		printf("%d\n", numOfPaths);
	}
    return 0;
}

// Fills the buffer with input data
void fill_buffer() 
{
	buffer_end = buffer + fread(buffer, 1, BUFFER_SIZE, stdin);
	buffer_p = buffer;
}

// Reads the next integer from the buffer
int next_int() 
{
	while (*buffer_p < '0' || *buffer_p > '9') buffer_p++;
	int result = 0;
	while (*buffer_p >= '0' && *buffer_p <= '9') 
	{
		result = result * 10 + (*buffer_p - '0');
		buffer_p++;
	}
	return result;
}

// Fills the adjacency matrix with the given conditions
void fill_adjacency_matrix(int vertices, int faces)
{
	// Set all vertices to 1 in the adjacency matrix
	// Set diagonal to 0
	for (int i = 0; i < vertices; i++)
	{
		for (int j = 0; j < vertices; j++)
		{
			if (i == j)
				adj_matrix[i][j] = 0; // No self-loops
			else
				adj_matrix[i][j] = 1; // All other pairs are connected
		}
	}

	for (int i = 0; i < faces; i++)
	{
		// Read the vertices in the current wall
		int numOfVertices = next_int();

		// Temporary container
		vector<int> currentWall(numOfVertices);
		for (int j = 0; j < numOfVertices; j++)
		{
			currentWall[j] = next_int();
		}

		// Generate all unique pairs of vertices from currentWall and set adj[u][v] / adj[v][u] to 0
		for (int j = 0; j < numOfVertices; j++)
		{
			for (int k = j + 1; k < numOfVertices; k++)
			{
				int u = currentWall[j];
				int v = currentWall[k];
				adj_matrix[u][v] = 0;
				adj_matrix[v][u] = 0;
			}
		}
	}
}

// Multiplies adjacency matrix by itself and counts paths of length 2
int count_paths(int vertices)
{
	int numOfCycles = 0;

	for (int i = 0; i < vertices; i++)
	{
		for (int j = i + 1; j < vertices; j++)
		{
			int pathCount = 0;
			for (int k = 0; k < vertices; k++)
			{
				pathCount += adj_matrix[i][k] * adj_matrix[k][j];
			}
			if (pathCount > 1)
			{
				numOfCycles += (long)pathCount * (pathCount - 1) / 2; // Combination of paths
			}
		}
	}
	return numOfCycles / 2;
}