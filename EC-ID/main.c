#include <stdio.h>
#include "generators.h"
#include <stdbool.h>
#include <Windows.h>

static long long status = 0;
#pragma warning(disable : 4996)
int main() {
	SetConsoleTitle(L"EC-ID");
	printf("EC-ID - Ecuadorian ID Generator\n");
	printf("This software can only generate the naturals RUCs\n");
	while (1) {
		printf("\nOptions:\n");
		printf("\n1. Generate random ID\n");
		printf("\n2. Generate all possible IDs\n");
		printf("\nChoose a option: ");
		unsigned int option = 0;
		scanf_s("%i", &option);
		setbuf(stdin, NULL);
		switch (option) {
			case 1:
				printf("\nDo you want to specify a specific province code? (y=1 or n=0): ");
				unsigned int specific_code = 0;
				scanf_s("%i", &specific_code);
				setbuf(stdin, NULL);
				switch (specific_code) {
				case 1: {
					unsigned int province_code = 0;
				TryAgain:
					printf("\nEnter the province code: ");
					scanf_s("%i", &province_code);
					setbuf(stdin, NULL);
					if(province_code == 0 || province_code > 24) {
						printf("\nThe province code %i is not a valid province code!\n", province_code);
						printf("Try again!\n");
						goto TryAgain;
					}
					else {
						random_id(province_code);
					}
					break;
				}
				case 0:
					random_id(0);
					break;
				default:
					printf("\nPlease, select a valid option!\n");
				}
				break;
			case 2:
				printf("\nDo you want to save the output? (y=1 or n=0): ");
				unsigned int save_output = 0;
				scanf_s("%i", &save_output);
				setbuf(stdin, NULL);
				switch (save_output) {
					case 1:
						printf("Where do you wan to save the generated output? (file=1 or stdout=2): ");
						unsigned int save_output;
						scanf_s("%i", &save_output);
						setbuf(stdin, NULL);
						switch (save_output) {
							case 1:
								all_ids(&status, true, true, "all_ids.dat");
								break;
							case 2:
								all_ids(&status, false, true, "stdout");
								break;
							default:
								printf("\nPlease, select a valid option!\n");
						}
						break;
					case 0:
						all_ids(&status, false, false,"null");
						break;
					default:
						printf("\nPlease, select a valid option!\n");
				}
				break;
			default:
				printf("\nPlease, select a valid option!\n");
		}
	}
}