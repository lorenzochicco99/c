#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
	int value;
	struct Node *next_node;
	struct Node *prev_node;
} Node; // define a struct Node

Node *create_node(int value)
{
	Node *node =
		malloc(sizeof(Node)); // allocate heap memory for a single Node struct
	node->value = value;
	node->next_node = NULL;
	node->prev_node = NULL;
	return node;
}

void bubble_order_nodes(Node **list, int array_length)
{
	for (int i = 0; i < array_length; ++i)
	{
		for (int j = 0; j < array_length - 1; ++j)
		{
			if (list[j]->value > list[j + 1]->value)
			{
				Node *temp = list[j];
				list[j] = list[j + 1];
				list[j + 1] = temp;
			}
		}
	}
}

void link_nodes(Node **nodes, int array_length)
{
	for (int i = 0; i < array_length; ++i)
	{
		nodes[i]->prev_node = (i == 0) ? NULL : nodes[i - 1];
		nodes[i]->next_node = (i == array_length - 1) ? NULL : nodes[i + 1];
	}
}

void free_nodes(Node **nodes, int array_length)
{
	for (int i = 0; i < array_length; ++i)
	{
		free(nodes[i]);
	}
}

void parse_inputs(int argc, char **argv, int *total_nodes, unsigned int *seed)
{
	if (argc != 3)
	{
		fprintf(stderr, "bro passa giusti i parametri");
		exit(1);
	}

	*total_nodes = atoi(argv[1]);
	*seed = (unsigned int)atoi(argv[2]);
}

int main(int argc, char **argv)
{

	int total_nodes;
	unsigned int seed;
	parse_inputs(argc, argv, &total_nodes, &seed);
	srand(seed);
	Node **nodes = malloc(total_nodes * sizeof(Node *));
	for (int i = 0; i < total_nodes; ++i)
	{
		int value = rand();
		nodes[i] = create_node(
			value); // populate array of nodes with pointers to the structs
	}

	printf("Pre sorting order is:\n");

	for (int i = 0; i < total_nodes; ++i)
	{
		printf("%d\n", nodes[i]->value);
	}

	bubble_order_nodes(nodes, total_nodes);

	printf("Post sorting order is:\n");
	for (int i = 0; i < total_nodes; ++i)
	{
		printf("%d\n", nodes[i]->value);
	}

	printf("Linking nodes:\n");
	link_nodes(nodes, total_nodes);
	printf("Freeing nodes:\n");
	free_nodes(nodes, total_nodes);
	free(nodes);
}
