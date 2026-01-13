#include <stdio.h>
#include <string.h>

void swap(char *c1, char *c2) {
	char temp = *c1;
	*c1 = *c2;
	*c2 = temp;
}

void print_rearrangement(char *string, int size) {
	for (int i1 = 0; i1 < size; i1++) {
		if (i1 != size - 1) {
			fprintf(stdout, "%c ", string[i1]);
		} else {
			fprintf(stdout, "%c", string[i1]);
		}
	}
	fprintf(stdout, "\n");
}

int next_permutation(char *string, int size, char *og_string) {
	int i = size - 2;
	while (i >= 0 && strchr(og_string, string[i]) >= strchr(og_string, string[i+1])) {
		i--;
	}
	if (i < 0) {
		return 0;
	}

	int j = size - 1;
	while (strchr(og_string, string[j]) <= strchr(og_string, string[i])) {
		j--;
	}
	swap(&string[i], &string[j]);

	int left = i + 1;
	int right = size - 1;
	while (left < right) {
		swap(&string[left], &string[right]);
		left++;
		right--;
	}

	return 1;
}



int main() {
	int string_size;
	scanf(" %i", &string_size);
	char string[string_size + 1];
	for (int j = 0; j < string_size; j++) {
		scanf(" %c", &string[j]);
	}
	char original_string[string_size + 1];
	strcpy(original_string, string);
	do {
		print_rearrangement(string, string_size);
	} while (next_permutation(string, string_size, original_string));

	return 0;
}
