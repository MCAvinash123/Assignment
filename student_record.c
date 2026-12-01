#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct student {
	int roll;
	char *name;
	float marks;
};


struct student *db = NULL;
int cnt = 0;

void menu(void)
{

	printf("\nMENU\ni. input p. print f. find d. Delete u. update s. sort S. save e. exit\n");
}


char *getstring()
{
	char *p = NULL;
	int i = 0;
	do {
		p = realloc(p,i+1);
		p[i] = getchar();
	} while(p[i++] != 10);

	p[i-1] = 0;
	return p;
}

void input()
{
	db = realloc(db, (cnt+1) * sizeof(struct student));

	printf("Enter Roll Number:\n");
	scanf("%d", &db[cnt].roll);

	printf("Enter Name\n");
	scanf(" ");
	db[cnt].name = getstring();

	printf("Enter marks\n");
	scanf("%f", &db[cnt].marks);

	cnt++;
}

void print(void)
{

	int i = 0;
	if (cnt == 0) {
		printf("Empty Record\n");
		return ;
	}
	for (i = 0; i < cnt; i++) {
		printf("%d. Roll Number: %d	Name: %s	Marks: %.2f\n", i+1, db[i].roll, db[i].name, db[i].marks);
	}
}

void find(void)
{
	int id;
	printf("Enter a Roll number to find\n");
	scanf("%d",&id);

	for(int i = 0; i < cnt; i++) {
		if(id == db[i].roll) {
			printf("%d. Roll Number: %d     Name: %s      Marks: %.2f\n", i+1, db[i].roll, db[i].name, db[i].marks);
			return ;
		}
	}
	cnt == 0? printf("Zero records\n"): printf("Not Found or Not in the list\n");
}



void delete(void)
{
	int id;
	int i;

	printf("Enter the Roll Number to delete\n");
	scanf("%d", &id);

	for (i = 0; i < cnt; i++) {
		if (id == db[i].roll) {
			memmove(db+i, db+i+1,(cnt-i-1)*sizeof(struct student));
			cnt--;
			db = realloc(db,cnt*sizeof(struct student));
			return ;
		}
	}
	if (i == cnt) printf("Not in the list\n");

}

void update(void)
{
	int id;
	int i;
	float temp;
	printf("Select the Roll number to upadte\n");
	print();
	scanf("%d",&id);

	for (i = 0; i < cnt; i++) {
		if (id == db[i].roll) {
			printf("Enter marks to change\n");
			scanf(" ");
			scanf("%f",&temp);

			db[i].marks = temp;
		}
	}

}

void sort(void)
{
	struct student temp;
	int i;
	int j;

	for (i = 0; i < cnt; i++) {
		for (j = i+1; j < cnt; j++)
		{
			if (db[i].marks > db[j].marks) {
				temp = db[i];
				db[i] = db[j];
				db[j] = temp;
			}
		}
	}
	print();
}


void save(void)
{
	FILE *fp = fopen("students.dat", "wb");
	if (fp == NULL) {
		printf("Error saving records!\n");
		return;
	}

	fwrite(&cnt, sizeof(int), 1, fp);


	for (int i = 0; i < cnt; i++) {
		int len = strlen(db[i].name) + 1;
		fwrite(&db[i].roll, sizeof(int), 1, fp);
		fwrite(&len, sizeof(int), 1, fp);
		fwrite(db[i].name, sizeof(char), len, fp);
		fwrite(&db[i].marks, sizeof(float), 1, fp);
	}

	fclose(fp);
	printf("Records saved successfully.\n");
}

void load(void)
{

	FILE *fp = fopen("students.dat", "rb");
	if (fp == NULL) {
		return;
	}

	int saved_cnt = 0;
	if (fread(&saved_cnt, sizeof(int), 1, fp) != 1) {
		fclose(fp);
		return;
	}

	db = realloc(db, saved_cnt * sizeof(struct student));
	cnt = saved_cnt;

	for (int i = 0; i < cnt; i++) {
		int len = 0;
		fread(&db[i].roll, sizeof(int), 1, fp);
		fread(&len, sizeof(int), 1, fp);

		db[i].name = malloc(len * sizeof(char));
		fread(db[i].name, sizeof(char), len, fp);

		fread(&db[i].marks, sizeof(float), 1, fp);
	}

	fclose(fp);
	printf("Loaded %d record(s).\n", cnt);
	print();
}

int main()
{
	load();
	char ch;

	while(1) {
		menu();
		printf("Enter choice:\n");
		scanf(" %c",&ch);

		switch(ch) {

			case 'i':
				input();
				break;

			case 'p':
				print();
				break;

			case 'f':
				find();
				break;

			case 'd':
				delete();
				break;

			case 'u':
				update();
				break;

			case 'e':
				return 0;
			case 's':
				sort();
				break;
			case 'S':
				save();
				break;
		
			default:
				printf("Select on from menu\n");
				break;
		}
	}
}
	
