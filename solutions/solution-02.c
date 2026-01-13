#include <linux/limits.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct HasseNode {
	char current;
	char *nexts;
	char *prevs;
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

struct HasseNode *find_node_by_name(struct HasseNode **node_array, int size, char name) {
	for (int i = 0; i < size; i++) {
		if (node_array[i]->current == name) {
			return node_array[i];
		}
	}
	return NULL;
}

char *format_finder_output(char *return_array) {
	int target_length = 1;
	for (unsigned int i = 0; i < strlen(return_array); i++) {
		if (return_array[i] != '0') {
			target_length++;
		}
	}
	char *output = calloc(target_length, sizeof(char));
	for (unsigned int i = 0; i < strlen(return_array); i++) {
		if (return_array[i] != '0') {
			char appendix[2] = {'0', '\0'};
			appendix[0] = return_array[i];
			strcat(output, appendix);
		}
	}
	free(return_array);
	return output;
}

char *find_nodes_with_no_children(struct HasseNode **node_array, int size) {
	char *return_array = calloc(size+1, sizeof(char));
	for (int i = 0; i < size; i++) {
		return_array[i] = '0'; //to differentiate empty spots from string endings
		if (strlen(node_array[i]->nexts) == 0) {
			return_array[i] = node_array[i]->current;
		}
	}
	return format_finder_output(return_array);
}

char *find_nodes_with_no_parents(struct HasseNode **node_array, int size) {
	char *return_array = calloc(size+1, sizeof(char));
	for (int i = 0; i < size; i++) {
		return_array[i] = '0'; //to differentiate empty spots from string endings
		if (strlen(node_array[i]->prevs) == 0) {
			return_array[i] = node_array[i]->current;
		}
	}
	return format_finder_output(return_array);
}


/*
int calc_max_height(struct HasseNode **node_array, int size, struct HasseNode *node) {
	if (strlen(node->nexts) == 0) {
		return 0;
	} else {
		int *arr_temp = calloc(strlen(node->nexts), sizeof(int));
		if (arr_temp != NULL) {
			for (unsigned int i = 0; i < strlen(node->nexts); i++) {
				arr_temp[i] = calc_max_height(node_array, size, find_node_by_name(node_array, size, node->nexts[i]));
			}
			int max_height = max(arr_temp, strlen(node->nexts));
			free(arr_temp);
			return max_height + 1;
		} else {
			fprintf(stderr, "calloc failed :(");
			return -1;
		}
	}
}

int calc_max_depth(struct HasseNode **node_array, int size, struct HasseNode *node) {
	if (strlen(node->prevs) == 0) {
		return 0;
	} else {
		int *arr_temp = calloc(strlen(node->prevs), sizeof(int));
		if (arr_temp != NULL) {
			for (unsigned int i = 0; i < strlen(node->prevs); i++) {
				arr_temp[i] = calc_max_height(node_array, size, find_node_by_name(node_array, size, node->prevs[i]));
			}
			int max_depth = max(arr_temp, strlen(node->prevs));
			free(arr_temp);
			return max_depth + 1;
		} else {
			fprintf(stderr, "calloc failed :(");
			return -1;
		}
	}
}

char find_min_node(struct HasseNode **node_array, int size, char *candidates_list) {
	int *heights = calloc(strlen(candidates_list), sizeof(int)); // WUTHERING?????
	if (heights != NULL) {
		for (unsigned int i = 0; i < strlen(candidates_list); i++) {
			struct HasseNode *current_candidate = find_node_by_name(node_array, size, candidates_list[i]);
			heights[i] = calc_max_height(node_array, size, current_candidate) + 1;
		}
		int max_height = max(heights, strlen(candidates_list));
		char output;
		int counter = 0;
		for (unsigned int i = 0; i < strlen(candidates_list); i++) {
			fprintf(stdout, "heights : %d\n", heights[i]); //!!!
			if (heights[i] == max_height) {
				output = candidates_list[i];
				counter++;
			}
		}
		fprintf(stdout, "heights : %d\n", max_height); //!!!
		if (counter == 1) {
			return output;
		}
	} else {
		fprintf(stderr, "calloc failed :(");
	}
	return '0';
}

char find_max_node(struct HasseNode **node_array, int size, char *candidates_list) {
	int *depths = calloc(strlen(candidates_list), sizeof(int));
	if (depths != NULL) {
		for (unsigned int i = 0; i < strlen(candidates_list); i++) {
			struct HasseNode *current_candidate = find_node_by_name(node_array, size, candidates_list[i]);
			depths[i] = calc_max_depth(node_array, size, current_candidate) + 1;
		}
		int max_depth = max(depths, strlen(candidates_list));
		char output;
		int counter = 0;
		for (unsigned int i = 0; i < strlen(candidates_list); i++) {
			fprintf(stdout, "depths : %d\n", depths[i]); //!!!
			if (depths[i] == max_depth) {
				output = candidates_list[i];
				counter++;
			}
		}
		if (counter == 1) {
			return output;
		}
	} else {
		fprintf(stderr, "calloc failed :(");
	}
	return '0';
}*/

void free_everything(struct HasseNode **node_array, int size) {
	for (int i = 0; i < size; i++) {
		if(node_array[i] != NULL) {
			if (node_array[i]->prevs != NULL) {
				free(node_array[i]->prevs);
			}
			if (node_array[i]->nexts != NULL) {
				free(node_array[i]->nexts);
			}
			free(node_array[i]);
		}
	}
	free(node_array);
}

void create_node(struct HasseNode **node_array, int size, int index) {
	node_array[index] = calloc(1, sizeof(struct HasseNode));
	if (node_array[index] == NULL) {
		fprintf(stderr, "calloc failed :(");
	}
	scanf(" %c", &node_array[index]->current);
	node_array[index]->nexts = calloc(size, sizeof(char));
	node_array[index]->prevs = calloc(size, sizeof(char));
}

void add_edge(struct HasseNode *parent, struct HasseNode *child) {
	char appendix[2] = {child->current, '\0'};
	char prefix[2] = {parent->current, '\0'};
	strcat(parent->nexts, appendix);
	strcat(child->prevs, prefix);
}

void swap_sort_chars(char *string) {
	int length = strlen(string);
	for (int i = 0; i < length; i++) {
		for (int j = 0; j < length - i - 1; j++) {
			if (strcmp(&string[j], &string[j + 1]) > 0) {
				char temp = string[j];
				string[j] = string[j+1];
				string[j+1] = temp;
			}
		}
	}
}



int main() {
	int node_count, edge_count;
	scanf(" %d %d", &node_count, &edge_count);
	struct HasseNode **node_array = calloc(node_count, sizeof(struct HasseNode *));
	if (node_array == NULL) {
		fprintf(stderr, "calloc failed :(");
		return 1;
	}



	for (int i = 0; i < node_count; i++) {
		create_node(node_array, node_count, i);
	}

	for (int i = 0; i <edge_count; i++) {
		char a, b;
		scanf(" %c %c", &a, &b);
		struct HasseNode *parent = find_node_by_name(node_array, node_count, a);
		struct HasseNode *child = find_node_by_name(node_array, node_count, b);
		add_edge(parent, child);
	}

	char *maxs = find_nodes_with_no_children(node_array, node_count);
	char *mins = find_nodes_with_no_parents(node_array, node_count);
	//char min_node = find_min_node(node_array, node_count, mins);
	//char max_node = find_max_node(node_array, node_count, maxs);
	char min_node = (strlen(mins) == 1) ? mins[0] : '0';
	char max_node = (strlen(maxs) == 1) ? maxs[0] : '0';
	swap_sort_chars(mins);
	swap_sort_chars(maxs);

	if (strlen(mins) != 0) {
		for (unsigned int i = 0; i < strlen(mins); i++) {
			fprintf(stdout, "%c ", mins[i]);
		}
	}
	fprintf(stdout, "\n");

	if (strlen(maxs) != 0) {
		for (unsigned int i = 0; i < strlen(maxs); i++) {
			fprintf(stdout, "%c ", maxs[i]);
		}
	}
	fprintf(stdout, "\n");

	if (min_node != '0') {
		fprintf(stdout, "%c\n", min_node);
	} else {
		fprintf(stdout, "-\n");
	}

	if (max_node != '0') {
		fprintf(stdout, "%c\n", max_node);
	} else {
		fprintf(stdout, "-\n");
	}

	if (mins != NULL) {
		free(mins);
	}
	if (maxs != NULL) {
		free(maxs);
	}


	free_everything(node_array, node_count);
	return 0;
}
