#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct HasseNode {
	char name;
	// these are meant to be null-terminated
	char *prev;
	char *next;
};

int max(int *arr, int size) {
	int m = 0;
	for (int i = 0; i < size; i++) {
		if (arr[i] > m) {
			m = arr[i];
		}
	}
	return m;
}

int min(int *arr, int size) {
	int m = INT32_MAX;
	for (int i = 0; i < size; i++) {
		if (arr[i] < m) {
			m = arr[i];
		}
	}
	return m;
}

//node_array stores pointers to nodes, no nodes share a name
struct HasseNode *find_node(char node_name, struct HasseNode **node_array, int size) {
	for (int i = 0; i < size; i++) {
		if (node_array[i]->name == node_name) {
			return node_array[i];
		}
	}
	return NULL; //this shouldn't happen with correct input
}

int calculate_depth(struct HasseNode *node, struct HasseNode **node_array, int node_array_size) {
	if (node->prev == NULL) {
		return 0;
	}

	int max_depth = 0;
	int arr_size = strlen(node->prev);

	int *depths = malloc(sizeof(int) * arr_size);
	if (depths == NULL) {
		fprintf(stderr, "malloc error in calc");
		return -1;
	}

	for (int i = 0; i < arr_size; i++) {
		struct HasseNode *prev_node = find_node(node->prev[i], node_array, node_array_size);
		depths[i] = calculate_depth(prev_node, node_array, node_array_size);
	}

	max_depth = max(depths, arr_size);
	free(depths);
	return max_depth + 1;
}

void free_everything(struct HasseNode **node_array, int node_array_size) {
	if (node_array != NULL) {
		for (int i = 0; i < node_array_size; i++) {
			if (node_array[i] != NULL) {
				if (node_array[i]->prev != NULL) {
					free(node_array[i]->prev);
				}
				if (node_array[i]->next != NULL) {
					free(node_array[i]->next);
				}
				free(node_array[i]);
			}
		}
		free(node_array);
	}
}


// (hopefully) alloc errors should not happen during tests
int create_struct(char *names_array, int index, struct HasseNode **node_array) {
	struct HasseNode *ptr = malloc(sizeof(struct HasseNode));
	if (ptr == NULL) {
		fprintf(stderr, "failed to alloc memory to node");
		return 1;
	}
	ptr->name = names_array[index];
	ptr->next = NULL;
	ptr->prev = NULL;
	node_array[index] = ptr;
	return 0;
}

int append_char(char **str_ptr, char char_to_add) {
	size_t old_len;
	if (*str_ptr == NULL) {
		old_len = 0;
	} else {
		old_len = strlen(*str_ptr);
	}

	char *new_str = realloc(*str_ptr, old_len + 2);
	if (new_str == NULL) {
		perror("failed to realloc memory for edge");
		return 1;
	}
	new_str[old_len] = char_to_add;
	new_str[old_len + 1] = '\0';
	*str_ptr = new_str;
	return 0;
}



int main() {
	int node_count, edge_count;
	scanf(" %d %d", &node_count, &edge_count);
	struct HasseNode **node_array = calloc(node_count, sizeof(struct HasseNode *));
	if (node_array == NULL) {
		fprintf(stderr, "failed to alloc memory to node array");
		return 1;
	}
	char names[node_count];
	for (int j = 0; j < node_count; j++) {
		scanf(" %c", &names[j]);
		if (create_struct(names, j, node_array) == 1) {
			free_everything(node_array, j);
			return 1;
		}
	}
	for (int j = 0; j < edge_count; j++) {
		char lower_node_name, upper_node_name;
		scanf(" %c %c", &lower_node_name, &upper_node_name);

		struct HasseNode *ptr_lower = find_node(lower_node_name, node_array, node_count);
		struct HasseNode *ptr_upper = find_node(upper_node_name, node_array, node_count);

		if ((ptr_lower == NULL) || (ptr_upper == NULL)) {
			fprintf(stderr, "edge refers to non-existent node\n");
			continue;
		}

		if (append_char(&(ptr_lower->next), upper_node_name) != 0 || append_char(&(ptr_upper->prev), lower_node_name) != 0) {
			free_everything(node_array, node_count);
			return 1;
		}
	}

	int prevdepth_array[node_count];
	for (int j = 0; j < node_count; j++) {
		prevdepth_array[j] = calculate_depth(node_array[j], node_array, node_count);
	}

	int prevdepth_max = max(prevdepth_array, node_count);
	int prevdepth_min = min(prevdepth_array, node_count);

	if (prevdepth_min == -1) {
		free_everything(node_array, node_count);
		return 1;
	}

	int cur = prevdepth_min;
	int counter = 1;
	while (cur <= prevdepth_max) {
		for (int j = 0; j < node_count; j++) {
			if (prevdepth_array[j] == cur) {
				fprintf(stdout, "%c %d\n", node_array[j]->name, counter);
				counter++;
			}
		}
		cur++;
	}

	free_everything(node_array, node_count);
}
