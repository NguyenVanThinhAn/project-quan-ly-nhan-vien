#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct{
	char empId[20];
	char name[50];
	char position[15];
	double baseSalary;
	int workDay;
}employeeData;

typedef struct{
	char logId[20];
	char empId[20];
	char date[20];
	char status[10];
}workDayData;

int accomplish(float number){
	int i = number;
	if(number > i){
		return i + 1;
	}
	return i;
}

int checkChar(char c, char *str, int index) {
    int len = strlen(str);

    if(c == '\n' || c == '\0')
        return 0;

    if(c >= '0' && c <= '9')
        return 1;

    if((c >= 'A' && c <= 'Z') ||
       (c >= 'a' && c <= 'z') ||
       c == '/')
        return 2;

    if(c == ' ') {
        if(index == 0) return 3;
        if(index == len - 1) return 3;
        return 2;
    }

    return 3;
}


int checkFormatDate(char *string){
	int ok = 1;

	if(string[0] < '0' || string[0] > '9' || string[1] < '0' || string[1] > '9'){
		printf("\nNgay khong hop le");
		ok = 0;
	}

	if(string[0] == '0' && string[1] == '0'){
		printf("\nNgay = 00 khong hop le");
		ok = 0;
	}

	if(string[2] != '/'){
		printf("\nThieu dau '/' sau ngay");
		ok = 0;
	}

	if(string[3] < '0' || string[3] > '9' || string[4] < '0' || string[4] > '9'){
		printf("\nThang khong hop le");
		ok = 0;
	}

	if(string[3] == '0' && string[4] == '0'){
		printf("\nThang = 00 khong hop le");
		ok = 0;
	}

	if(string[5] != '/'){
		printf("\nThieu dau '/' sau thang");
		ok = 0;
	}

	{
		if((string[6] < '0' || string[6] > '9') ||
		   (string[7] < '0' || string[7] > '9') ||
		   (string[8] < '0' || string[8] > '9') ||
		   (string[9] < '0' || string[9] > '9')){
			printf("\nNam khong hop le");
			ok = 0;
		}
	}

	if(!ok){
		printf("\nCu phap date sai format(dd/mm/yyyy)");
		return 0;
	}

	int day = (string[0] - '0') * 10 + (string[1] - '0');
	int month = (string[3] - '0') * 10 + (string[4] - '0');
	int year = (string[6] - '0') * 1000 + (string[7] - '0') * 100 + (string[8] - '0') * 10 + (string[9] - '0');

	int maxDay = 31;

	if(month < 1 || month > 12){
		printf("\nThang %d khong ton tai", month);
		return 0;
	}

	if(month == 4 || month == 6 || month == 9 || month == 12){
		maxDay = 30;
	}

	if(month == 2){
		if((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0))
			maxDay = 29;
		else
			maxDay = 28;
	}

	if(day < 1 || day > maxDay){
		printf("\nNgay %d khong hop le trong thang %d nam %d", day, month, year);
		return 0;
	}

	return 1;
}


int getNumber(char suggest[], int min, int max){
    char buffer[100];
    int number;

    do{
        printf("\n%s: ", suggest);

        if(!fgets(buffer, sizeof(buffer), stdin)) continue;
        buffer[strcspn(buffer, "\n")] = '\0';

        if(buffer[0] == '\0'){
            printf("Khong duoc de trong!\n");
            continue;
        }

        int invalid = 0;
        number = 0;

        for(int i = 0; buffer[i]; i++){
            int t = checkChar(buffer[i], buffer, i);

            if(t != 1){  
                invalid = 1;
                break;
            }

            number = number * 10 + (buffer[i] - '0');
        }

        if(invalid){
            printf("Chi duoc nhap so!\n");
            continue;
        }

        if(number < min || number > max){
            printf("\nVui long nhap so lon hon hoac bang %d va nho hon hoac bang %d", min, max);
        }else{
            break;
        }

    } while(1);

    return number;
}

int getDouble(char suggest[], double min, double max){
    char buffer[100];
    double number;

    do{
        printf("\n%s: ", suggest);

        if(!fgets(buffer, sizeof(buffer), stdin)) continue;
        buffer[strcspn(buffer, "\n")] = '\0';

        if(buffer[0] == '\0'){
            printf("Khong duoc de trong!\n");
            continue;
        }

        int invalid = 0;
        number = 0;
        double fraction = 0;
        double factor = 0.1;
        int dot_seen = 0;

        for(int i = 0; buffer[i]; i++){

            int t = checkChar(buffer[i], buffer, i);

            if(buffer[i] == '.'){
                if(dot_seen){
                    invalid = 1;
                    break;
                }
                dot_seen = 1;
                continue;
            }

            if(t == 1){
                if(!dot_seen){
                    number = number * 10 + (buffer[i] - '0');
                } else {
                    fraction += (buffer[i] - '0') * factor;
                    factor /= 10;
                }
            } else {
                invalid = 1;
                break;
            }
        }

        number += fraction;

        if(invalid){
            printf("Chi duoc nhap so va dau cham!\n");
            continue;
        }

        if(number < min || number > max){
            printf("\nVui long nhap so lon hon hoac bang %.2f va nho hon hoac bang %.2f", min, max);
        }else{
            break;
        }

    } while(1);

    return number;
}

void getString(char *string, const char suggest[], int size, int minLen, int maxLen) {
    if (minLen < 0) minLen = 0;
    if (maxLen <= 0 || maxLen >= size) maxLen = size - 1;

    do {
        printf("\n%s: ", suggest);

        if(!fgets(string, size, stdin)) continue;
        string[strcspn(string, "\n")] = '\0';

        if(string[0] == '\0'){
            printf("Khong duoc de trong!\n");
            continue;
        }

        int invalid = 0;
        for(int i = 0; string[i]; i++){
            int t = checkChar(string[i], string, i);
            if(t == 3 || t == 0){
                invalid = 1;
                break;
            }
        }

        if(invalid){
            printf("Khong duoc nhap ky tu dac biet hoac space o dau/cuoi!\n");
            continue;
        }

        int len = strlen(string);
        if(len < minLen || len > maxLen){
            printf("Vui long nhap lon hon %d ky tu va toi da %d ky tu!\n", minLen, maxLen);
        } else {
            break;
        }

    } while (1);
}


//tim kiem vi tri dua tren id nhan vien
int getEmployeeFromId(employeeData *arr, int currentEmployee, char *inputId){
    for(int i = 0;i < currentEmployee;i++){
        if(strcmp(arr[i].empId,inputId) == 0){
            return i;
        }
    }
    return -1;
}

//tim kiem vi tri dua tren id chuyen khoan
int getWorkDayFromId(workDayData *arr, int currentEmployee, char *inputId){
    for(int i = 0;i < currentEmployee;i++){
        if(strcmp(arr[i].empId,inputId) == 0){
            return i;
        }
    }
    return -1;
}

// tim giao dich cham cong thong qua id nv va date
int getWorkDayIndex(workDayData *arr, int currentWorkDays, char *empId, char *date){
    for(int i = 0; i < currentWorkDays; i++){
        if(strcmp(arr[i].empId, empId) == 0 &&
           strcmp(arr[i].date, date) == 0){
            return i;
        }
    }
    return -1;
}



//them nhan vien
void addEmployee(employeeData *arr, int *currentEmployee) {
    int quantity = getNumber("Nhap so luong(1-10)", 1, 10);
    int oldMember = *currentEmployee;
    *currentEmployee += quantity;
   for(int i = oldMember; i < oldMember + quantity; i++) {
	    while(1){
	    	
	    	printf("Nhan vien thu %d",i+1);
	    	
	        getString(arr[i].empId, "Nhap ID nhan vien (toi da 20 ky tu)", sizeof(arr[i].empId), 1, 20);
	        if(getEmployeeFromId(arr, i, arr[i].empId) >= 0){
	            printf("\nID nay da ton tai, vui long nhap lai!\n");
	        } else {
	            break;
	        }
	    }

        getString(arr[i].name, "Nhap ten nhan vien (toi da 50 ky tu)", sizeof(arr[i].name), 1, 50);
        getString(arr[i].position, "Nhap chuc vu (toi da 15 ky tu)", sizeof(arr[i].position), 1, 15);

        arr[i].baseSalary = getDouble("Nhap luong co ban (1000 - 16000)", 1000, 16000);
        arr[i].workDay = 0;
        printf("\nThem nhan vien thanh cong!\n");
    }
}

//Chinh sua thong tin nhan vien
void editEmployee(employeeData *arr, int *currentEmployee){
	char inputId[20];
	
	getString(inputId, "Nhap id nhan vien muon tim(toi da 20 ky tu)", sizeof(inputId), 1, 20);
	
	int index = getEmployeeFromId(arr,*currentEmployee,inputId);
	
	if(index >= 0){
		printf("\n\nSua thong tin cua nhan vien: ");
        getString(arr[index].position, "Nhap chuc vu (toi da 15 ky tu)", sizeof(arr[index].position), 1, 15);
        arr[index].baseSalary = getDouble("Nhap luong co ban (1000 - 16000)", 1000, 16000);  
	}else{
		printf("\nKhong ton tai nhan vien voi id nay");
	}
}

//xoa nhan vien
void deleteEmployee(employeeData *arr, int *currentEmployee){
	char inputId[20],isAccept = 0;
	
	getString(inputId, "Nhap id nhan vien muon xoa(toi da 20 ky tu)", sizeof(inputId), 1, 20);
	
	int index = getEmployeeFromId(arr,*currentEmployee,inputId);
	
	if(index >= 0){
		
		isAccept = getNumber("Ban co chac muon xoa nhan vien nay?(0 = huy, 1 = dong y)",0,1);
		if(isAccept){
				for(int i = index;i < *currentEmployee - 1;i++){
					arr[i] = arr[i+1];
				}
				arr[*currentEmployee - 1] = {0};
				--(*currentEmployee);
		}
	}else{
		printf("\nKhong ton tai nhan vien voi id nay");
	}
}

int viewEmployeeList(employeeData *arr, int *currentEmployee){
	// khoi tao bien
    int currentPage = 1;
    int employeePerPage = 5;
    int startPage = (currentPage - 1) * employeePerPage;
    int endPage = startPage + employeePerPage - 1;
    int totalPage = accomplish((float)*currentEmployee / employeePerPage);
	
	//check xem co nhan su nao ko
	if(!(*currentEmployee)){
		printf("\nLoi, khong co nhan su nao!");
		return 0;
	};
	printf("\n-------------EMPLOYEE-PAGE-------------");
	printf("\nTong: %d nhan vien",*currentEmployee);
	do{
		//nhap lua chon neu = 0 la thoat
		printf("\n0: thoat\n1-%d: hien thi cac trang tuong ung",totalPage);
		currentPage = getNumber("Lua chon cua ban: ",0,totalPage);
		if(!currentPage){
			printf("\nDa thoat danh sach nhan vien"); // thoat
		}else{
			startPage = (currentPage - 1) * employeePerPage;
			endPage = startPage + employeePerPage - 1;
			if(endPage > *currentEmployee-1){ // neu lon hon phan tu cuoi cung thi gia tri bang phan tu cuoi cung
				endPage = *currentEmployee-1;
			}
			
			printf("\n-------------PAGE: %d/%d-------------",currentPage,totalPage);
			for(int i = startPage;i <= endPage;i++){
				printf("\nID: %s | NAME: %s | POSITION: %s | BASESALARY: %lf | WORKDAYS: %d", arr[i].empId, arr[i].name, arr[i].position, arr[i].baseSalary, arr[i].workDay);
			}
		}
		
		
	}while(currentPage);
	return 0;
}

void findByName(employeeData *arr, int *currentEmployee){
	char inputName[100];
	int isFound = 0;
	getString(inputName,"Nhap ten nhan vien ban muon tim(toi thieu 1-50)",sizeof(inputName),1,50);
	
	for(int i = 0;i < *currentEmployee;i++){
		if(strstr(arr[i].name,inputName) != NULL){
			isFound = 1;
			printf("\nID: %s | NAME: %s | POSITION: %s | BASESALARY: %lf | WORKDAYS: %d", arr[i].empId, arr[i].name, arr[i].position, arr[i].baseSalary, arr[i].workDay);
		}
	}
	if(!isFound){
		printf("\nKhong tim thay ten nao trung khop!");
	}
}

void sortByBaseSalary(employeeData *arr, int *currentEmployee){
	int i,j,selection;
	employeeData insertionMember;
	
	selection = getNumber("Sap xep tu lon den be, hoac nguoc lai(1 hoac 0)",0,1);
	
	if(selection){
		for(i = 1;i < *currentEmployee;i++){
		insertionMember = arr[i];
		j = i - 1;
			while(j >= 0 && arr[j].baseSalary < arr[j+1].baseSalary){
				arr[j+1].baseSalary = arr[j].baseSalary;
				j--;
			}
			arr[j+1] = insertionMember;
		}
	}else{
		for(i = 1;i < *currentEmployee;i++){
			insertionMember = arr[i];
			j = i - 1;
			while(j >= 0 && arr[j].baseSalary > arr[j+1].baseSalary){
				arr[j+1].baseSalary = arr[j].baseSalary;
				j--;
			}
			arr[j+1] = insertionMember;	
		}
	}
	printf("\nSap xep thanh cong!");
}

void timekeeping(workDayData *arr, int *currentWorkDays,
                 employeeData *employees, int *currentEmployee){

    int quantity = getNumber("Nhap so luong(1-10)", 1, 10);
    int oldWorkDay = *currentWorkDays;
    *currentWorkDays += quantity;

    for(int i = oldWorkDay; i < oldWorkDay + quantity; i++){
        printf("\n--- Giao dich thu %d ---\n", i + 1);

        // 1. Nhap ma giao dich
        while(1){
            getString(arr[i].logId, "Nhap ID giao dich", sizeof(arr[i].logId), 1, 20);

            int duplicate = 0;
            for(int j = 0; j < i; j++){
                if(strcmp(arr[j].logId, arr[i].logId) == 0){
                    duplicate = 1;
                    break;
                }
            }
            if(duplicate){
                printf("\nID giao dich da ton tai, vui long nhap lai!\n");
            } else break;
        }

        // 2. Nhap ID nhan vien
        int indexEmployee;
        while(1){
            getString(arr[i].empId, "Nhap ID nhan vien", sizeof(arr[i].empId), 1, 20);
            indexEmployee = getEmployeeFromId(employees, *currentEmployee, arr[i].empId);

            if(indexEmployee < 0){
                printf("\nKhong tim thay nhan vien co ma: %s\n", arr[i].empId);
            } else break;
        }

        // 3. nhap ngay cham cong
        while(1){
            getString(arr[i].date, "Nhap ngay cham cong", sizeof(arr[i].date), 1, 20);
            if(checkFormatDate(arr[i].date)){

                // kiem tra xem da cham chua
                int exist = getWorkDayIndex(arr, i, arr[i].empId, arr[i].date);

                if(exist >= 0){
                    printf("\nNhan vien %s da duoc cham cong vao ngay nay roi.\n", arr[i].empId);
                } else break;
            }
        }

        // 4. nhap trang thai
        getString(arr[i].status, "Nhap trang thai", sizeof(arr[i].status), 1, 10);

        // 5. Tang workday cho nv
        employees[indexEmployee].workDay++;

        printf("\nCham cong ngay %s cho nhan vien %s thanh cong.\n",arr[i].date, arr[i].empId);
    }
}


int viewWorkDayList(workDayData *arr, int *currentWorkDays){
    if(!(*currentWorkDays)){
        printf("\nLoi, khong co giao dich cham cong nao!\n");
        return 0;
    }

    int currentPage = 1;
    int itemsPerPage = 5;
    int startPage, endPage;
    int totalPage = accomplish((float)(*currentWorkDays) / itemsPerPage);

    printf("\n-------------WORKDAY-PAGE-------------");
    printf("\nTong: %d giao dich\n", *currentWorkDays);

    do {
        printf("\n0: thoat\n1-%d: hien thi cac trang tuong ung", totalPage);
        currentPage = getNumber("Lua chon cua ban: ", 0, totalPage);

        if(currentPage == 0){
            printf("\nDa thoat danh sach cham cong\n");
        } else {
            startPage = (currentPage - 1) * itemsPerPage;
            endPage = startPage + itemsPerPage - 1;
            if(endPage > *currentWorkDays - 1){
                endPage = *currentWorkDays - 1;
            }

            printf("\n-------------PAGE: %d/%d-------------", currentPage, totalPage);
            for(int i = startPage; i <= endPage; i++){
                printf("\nLOGID: %s | EMPID: %s | DATE: %s | STATUS: %s",arr[i].logId, arr[i].empId, arr[i].date, arr[i].status);
            }
        }

    } while(currentPage);

    return 0;
}




void menu(){
	printf("\n================= MENU ==================");
	printf("\n||     1. Them nhan vien moi           ||");
	printf("\n||     2. Cap nhat ho so nhan vien     ||");
	printf("\n||     3. Xoa nhan vien                ||");
	printf("\n||     4. Hien thi danh sach           ||");
	printf("\n||     5. Tra cuu                      ||");
	printf("\n||     6. Sap xep danh sach            ||");
	printf("\n||     7. Cham cong                    ||");
	printf("\n||     8. Xem bang cong                ||");
	printf("\n||     9. Thoat chuong trinh           ||");
	printf("\n=========================================");
}

int main(){
	int n;
	int choice,currentEmployee = 27,currentWorkDays = 0;
	workDayData workDays[100];
	employeeData employeeList[100] = {
        {"E001","Nguyen Van A","Manager",5000,0},
        {"E002","Tran Thi B","Staff",3000,0},
        {"E003","Le Van C","Staff",3200,0},
        {"E004","Pham Thi D","Staff",3100,0},
        {"E005","Hoang Van E","Staff",3050,0},
        {"E006","Nguyen Thi F","Manager",5200,0},
        {"E007","Tran Van G","Staff",3300,0},
        {"E008","Le Thi H","Staff",3000,0},
        {"E009","Pham Van I","Staff",3400,0},
        {"E010","Hoang Thi J","Staff",3150,0},
        {"E011","Nguyen Van K","Staff",3100,0},
        {"E012","Tran Thi L","Manager",5500,0},
        {"E013","Le Van M","Staff",3200,0},
        {"E014","Pham Thi N","Staff",3000,0},
        {"E015","Hoang Van O","Staff",3250,0},
        {"E016","Nguyen Thi P","Staff",3300,0},
        {"E017","Tran Van Q","Manager",6000,0},
        {"E018","Le Thi R","Staff",3100,0},
        {"E019","Pham Van S","Staff",3000,0},
        {"E020","Hoang Thi T","Staff",3050,0},
        {"E021","Nguyen Van U","Staff",3200,0},
        {"E022","Tran Thi V","Staff",3300,0},
        {"E023","Le Van W","Staff",3100,0},
        {"E024","Pham Thi X","Manager",5800,0},
        {"E025","Hoang Van Y","Staff",3000,0},
        {"E026","Nguyen Thi Z","Staff",3250,0},
        {"E027","Tran Van AA","Staff",3150,0},
//        {"E028","Le Thi BB","Staff",3050,0},
//        {"E029","Pham Van CC","Staff",3200,0},
//        {"E030","Hoang Thi DD","Staff",3300,0},
//        {"E031","Hoang Thi Skibidi","Staff",3300,0},
    };
	
	

	do{
		menu();
		printf("\n");
		choice = getNumber("Nhap lua chon cua ban 1-9",1,9);
		switch(choice){
			case 1:
				addEmployee(employeeList,&currentEmployee);
				break;
			case 2:
				editEmployee(employeeList,&currentEmployee);
			    break;
			case 3:
				deleteEmployee(employeeList,&currentEmployee);
				break;
			case 4:
				viewEmployeeList(employeeList,&currentEmployee);
				break;
			case 5:
				findByName(employeeList,&currentEmployee);
				break;
			case 6:
				sortByBaseSalary(employeeList,&currentEmployee);
				break;
			case 7:
				timekeeping(workDays,&currentWorkDays,employeeList,&currentEmployee);
				break;
			case 8:
				viewWorkDayList(workDays, &currentWorkDays);
				break;
			case 9:
				printf("Ban da thoat chuong trinh!");
				break;
			default:
				printf("Khong co lua chon ban chon!!! Vui long chon lai");
		}
	}while(choice != 9);
}
