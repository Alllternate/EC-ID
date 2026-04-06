#include "generators.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <time.h>

#define ID_MAX_LENGHT 10

const unsigned int PROVINCES[] = { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24 };
const unsigned int COEFFICIENTS[] = { 2,1,2,1,2,1,2,1,2 };

void get_digits(unsigned int input, unsigned int* output, unsigned short lenght);

unsigned int check_digit(const unsigned int* id);

void id2string(const unsigned int*input, char* output, unsigned int lenght);

unsigned int sum_products(const unsigned int* input, unsigned int lenght);

void print_summary(unsigned long long* status, bool save_to_file, char* file_name);

void random_id(unsigned specific_province) {
	unsigned int id[ID_MAX_LENGHT] = { 0,0,0,0,0,0,0,0,0,0 };
	srand(time(NULL));
	unsigned int province_code = 0;
	if (specific_province) {
		province_code = specific_province;
	}
	else {
		province_code = (rand() % 25);
	}
	if (province_code >= 10) {
		unsigned int digits[2];
		get_digits(province_code, digits, 2);
		id[0] = digits[0];
		id[1] = digits[1];
	}
	else {
		id[0] = 0;
		id[1] = province_code;
	}
	id[2] = (rand() % 6);
	id[3] = (rand() % 10);
	id[4] = (rand() % 10);
	id[5] = (rand() % 10);
	id[6] = (rand() % 10);
	id[7] = (rand() % 10);
	id[8] = (rand() % 10);
	id[9] = check_digit(id);
	char string_id[ID_MAX_LENGHT+2];
	id2string(id, string_id, ID_MAX_LENGHT);
	string_id[11] = '\n';
	printf("\nYour random ID: %s\n", string_id);
}

void all_ids(unsigned long long *status, bool create_file, bool print_output, char* file_name) {
	unsigned int id[ID_MAX_LENGHT] = { 0,0,0,0,0,0,0,0,0,0 };
	unsigned int i_id = 0;
	FILE* file_descriptor = NULL;
	if (create_file) {
		fopen_s(&file_descriptor, file_name, "a");
	}
	else {
		file_descriptor = stdout;
	}
	for (int i = 0; i < 24; i++) {
		if (PROVINCES[i] >= 10) {
			unsigned int digits[2] = { 0,0 };
			get_digits(PROVINCES[i], digits, 2);
			id[i_id] = digits[0];
			i_id++;
			id[i_id] = digits[1];
			i_id++;
		}
		else {
			id[i_id] = 0;
			i_id++;
			id[i_id] = PROVINCES[i];
			i_id++;
		}

		for (int digit_3 = 0; digit_3 < 6; digit_3++) {
			id[i_id] = digit_3;
			i_id++;
			for (int digit_4 = 0; digit_4 < 10; digit_4++) {
				id[i_id] = digit_4;
				i_id++;
				for (int digit_5 = 0; digit_5 < 10; digit_5++) {
					id[i_id] = digit_5;
					i_id++;
					for (int digit_6 = 0; digit_6 < 10; digit_6++) {
						id[i_id] = digit_6;
						i_id++;
						for (int digit_7 = 0; digit_7 < 10; digit_7++) {
							id[i_id] = digit_7;
							i_id++;
							for (int digit_8 = 0; digit_8 < 10; digit_8++) {
								id[i_id] = digit_8;
								i_id++;
								for (int digit_9 = 0; digit_9 < 10; digit_9++) {
 									id[i_id] = digit_9;
									i_id++;

									id[i_id] = check_digit(id);
									char string_id[ID_MAX_LENGHT+2];
									id2string(id, string_id, ID_MAX_LENGHT);
									string_id[11] = '\n';
									(*status)++;
									if (print_output) {
										fwrite(string_id, 1, 12, file_descriptor);
									}
									i_id--;
								}
								i_id--;
							}
							i_id--;
						}
						i_id--;
					}
					i_id--;
				}
				i_id--;
			}
			i_id--;
		}
		i_id--;
		i_id--;
		for (int k = 0; k < ID_MAX_LENGHT; k++) {
			id[k] = 0;
		}
	}
	if (create_file) {
		fclose(file_descriptor);
	}
	printf("\nAll IDs generated successfully!\n");
	print_summary(status, create_file, file_name);
}

void get_digits(unsigned int input, unsigned int* output, unsigned short lenght) {
	int current_digit = 0;
	unsigned int* temp = (int*)malloc(lenght * sizeof(unsigned int));
	while (input) {
		temp[current_digit] = input % 10;
		current_digit++;
		input /= 10;
	}
	int current_index = 0;
	for (int j = lenght - 1; j >= 0; j--) {
		output[current_index] = temp[j];
		current_index++;
	}
	free(temp);
}

unsigned int check_digit(const unsigned int* id) {
	unsigned int digit = 0;
	const int LENGHT = 9;
	unsigned int products[9];
	for (int i = 0; i < LENGHT; i++) {
		unsigned int temp_product = 0;
		temp_product = COEFFICIENTS[i] * id[i];
		if (temp_product >= 10) {
			temp_product -= 9;
			products[i] = temp_product;
		}
		else
			products[i] = temp_product;
	}
	unsigned int sum = sum_products(products, 9);
	unsigned int mod = sum % 10;
	if (mod == 0)
		digit = mod;
	else
		digit = 10 - mod;

	return digit;
}

void id2string(const unsigned int* input, char* output, unsigned int lenght) {
	for (unsigned int i = 0; i < lenght+1; i++) {
		if (i == lenght) {
			output[i] = '\0';
			break;
		}
		output[i] = input[i] + '0';
	}
}

unsigned int sum_products(const unsigned int* input, unsigned int lenght) {
	unsigned int sum = 0;
	for (unsigned int i = 0; i < lenght; i++) {
		sum += input[i];
	}
	return sum;
}

void print_summary(unsigned long long* status, bool save_to_file, char* file_name) {
	printf("\nEC-ID Summary: ");
	printf("\n\tTotal IDs generated: %lli", *status);
	printf("\n\tGenerated output saved in: %s", file_name);
}