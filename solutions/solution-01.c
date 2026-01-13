#include <stdio.h>
#include <stdlib.h>

struct Relation {
	char first;
	char second;
};

// in the context of this 0 generally means FALSE and 1 generally means TRUE
// this is mostly in case I forget to check func output directly as this is how IFs work in C

int find_relation(struct Relation **relations_array, int size, char first_element, char second_element) {
	for (int i = 0; i < size; i++) {
		if ((relations_array[i]->first == first_element) && (relations_array[i]->second == second_element)) {
			return 1;
		}
	}
	return 0;
}

int check_reflexivity(struct Relation **relations_array, int size, char *elements_array, int element_count) {
	for (int i = 0; i < element_count; i++) {
		if ((find_relation(relations_array, size, elements_array[i], elements_array[i])) == 0) {
			return 0;
		}
	}
	return 1;
}

int check_symmetry(struct Relation **relations_array, int size) {
	for (int i = 0; i < size; i++) {
		if (find_relation(relations_array, size, relations_array[i]->second, relations_array[i]->first) == 0) {
			return 0;
		}
	}
	return 1;
}

int check_transitivity(struct Relation **relations_array, int size) {
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			if ((j != i) && (relations_array[i]->second == relations_array[j]->first) && (find_relation(relations_array, size, relations_array[i]->first, relations_array[j]->second) == 0)) {
				return 0;
			}
		}
	}
	return 1;
}

int check_antisymmetry(struct Relation **relations_array, int size) {
	for (int i = 0; i < size; i++) {
		if ((find_relation(relations_array, size, relations_array[i]->second, relations_array[i]->first) == 1) && relations_array[i]->first != relations_array[i]->second) {
			return 0;
		}
	}
	return 1;
}

void clean_array_of_pointers(struct Relation **array, int size) {
	for (int i = 0; i < size; i++) {
		if (array[i] != NULL) {
			free(array[i]);
		}
	}
}



int main() {
	char return_string[5] = "****";
	int n, m;
	scanf("%d %d", &n, &m);

	char arr_set[n];
	for (int i = 0; i < n; i++) {
		scanf(" %c", &arr_set[i]);
	}

	struct Relation *arr_relations[m] = {};
	for (int i = 0; i < m; i++) {
		arr_relations[i] = malloc(sizeof(struct Relation));
		if (arr_relations[i] == NULL) {
			fprintf(stderr, "malloc in main failed");
		}
		scanf(" %c %c", &arr_relations[i]->first, &arr_relations[i]->second);
	}

	if (check_reflexivity(arr_relations, m, arr_set, n) == 1) {
		return_string[0] = 'R';
	}
	if (check_symmetry(arr_relations, m) == 1) {
		return_string[1] = 'S';
	}
	if(check_transitivity(arr_relations, m) == 1) {
		return_string[2] = 'T';
	}
	if (check_antisymmetry(arr_relations, m) == 1) {
		return_string[3] = 'A';
	}

	fprintf(stdout, "%s\n", return_string);

	clean_array_of_pointers(arr_relations, m);
	return 0;
}
