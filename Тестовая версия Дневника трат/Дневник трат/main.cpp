#include "Dnevnik.h"

int main() {
	setlocale(LC_ALL, "Russian");
    
    Date date;
    date.Langugage("Russian");
   
    Diary diary;
    int choice;

	diary.Help();
	diary.Menu();

    return 0;
}
