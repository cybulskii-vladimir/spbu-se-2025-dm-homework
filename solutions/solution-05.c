#include <stdio.h>

void print_combination(char *string, int length) {
	for (int i = 0; i < length; i++) {
		if (i != length - 1) {
			fprintf(stdout, "%c ", string[i]);
		} else {
			fprintf(stdout, "%c", string[i]);
		}
	}
	fprintf(stdout, "\n");
}

void combine_k_length(char *string, int string_length, char *current_combination, int current_index, int start_index, int combination_length) {
	if (current_index == combination_length) {
		print_combination(current_combination, combination_length);
		return;
	}

	for (int i = start_index; i < string_length; i++) {
		current_combination[current_index] = string[i];
		combine_k_length(string, string_length, current_combination, current_index + 1, i + 1, combination_length);
	}
}



int main() {
	int string_size, k_len;
	scanf(" %i %i", &string_size, &k_len);

	char string[string_size + 1];

	for (int j = 0; j < string_size; j++) {
		scanf(" %c", &string[j]);
	}
	string[string_size] = '\0';

	char current_combination[k_len + 1];
	current_combination[k_len] = '\0';

	combine_k_length(string, string_size, current_combination, 0, 0, k_len);

	return 0;
}
