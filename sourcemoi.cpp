#include <stdio.h>
#include <string.h>
#include <ctype.h>

const int MAXSIZE = 1000;

// Cau truc luu thong tin nhan vien
typedef struct{
	char empId[20];      // Ma nhan vien
	char name[50];       // Ten nhan vien
	char position[15];   // Chuc vu
	double baseSalary;   // Luong co ban
	int workDay;         // So ngay lam viec
} employeeData;

// Cau truc luu du lieu cham cong
typedef struct{
	char logId[20];      // Ma giao dich cham cong
	char empId[20];      // Ma nhan vien
	char date[20];       // Ngay cham cong (dd/mm/yyyy)
	char status[10];     // Trang thai (di lam/nghi)
} workDayData;

// Ham lam tron so thuc len so nguyen gan nhat
int accomplish(float number){
	int i = number;
	if(number > i){
		return i + 1;
	}
	return i;
}

// Ham kiem tra ky tu hop le
// Return: 0 = ky tu ket thuc, 1 = chu so, 2 = chu cai/dau cach hop le, 3 = ky tu khong hop le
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
		if(index == 0) return 3;          // Khong cho phep space o dau
		if(index == len - 1) return 3;    // Khong cho phep space o cuoi
		return 2;
	}

	return 3;  // Ky tu dac biet khong hop le
}

// Ham kiem tra dinh dang ngay thang (dd/mm/yyyy)
int checkFormatDate(char *string){
	int ok = 1;

	// Kiem tra 2 chu so ngay
	if(string[0] < '0' || string[0] > '9' || string[1] < '0' || string[1] > '9'){
		printf("\nNgay khong hop le");
		ok = 0;
	}

	if(string[0] == '0' && string[1] == '0'){
		printf("\nNgay = 00 khong hop le");
		ok = 0;
	}

	// Kiem tra dau '/' sau ngay
	if(string[2] != '/'){
		printf("\nThieu dau '/' sau ngay");
		ok = 0;
	}

	// Kiem tra 2 chu so thang
	if(string[3] < '0' || string[3] > '9' || string[4] < '0' || string[4] > '9'){
		printf("\nThang khong hop le");
		ok = 0;
	}

	if(string[3] == '0' && string[4] == '0'){
		printf("\nThang = 00 khong hop le");
		ok = 0;
	}

	// Kiem tra dau '/' sau thang
	if(string[5] != '/'){
		printf("\nThieu dau '/' sau thang");
		ok = 0;
	}

	// Kiem tra 4 chu so nam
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

	// Chuyen chuoi sang so nguyen
	int day = (string[0] - '0') * 10 + (string[1] - '0');
	int month = (string[3] - '0') * 10 + (string[4] - '0');
	int year = (string[6] - '0') * 1000 + (string[7] - '0') * 100 + (string[8] - '0') * 10 + (string[9] - '0');

	int maxDay = 31;

	// Kiem tra thang hop le (1-12)
	if(month < 1 || month > 12){
		printf("\nThang %d khong ton tai", month);
		return 0;
	}

	// Xac dinh so ngay toi da cua thang
	if(month == 4 || month == 6 || month == 9 || month == 12){
		maxDay = 30;
	}

	// Kiem tra nam nhuan cho thang 2
	if(month == 2){
		if((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0))
			maxDay = 29;
		else
			maxDay = 28;
	}

	// Kiem tra ngay hop le trong thang
	if(day < 1 || day > maxDay){
		printf("\nNgay %d khong hop le trong thang %d nam %d", day, month, year);
		return 0;
	}

	return 1;
}

// Ham nhap so nguyen trong khoang [min, max]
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

		// Kiem tra tung ky tu phai la chu so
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

		// Kiem tra so trong khoang cho phep
		if(number < min || number > max){
			printf("\nVui long nhap so lon hon hoac bang %d va nho hon hoac bang %d", min, max);
		}else{
			break;
		}

	} while(1);

	return number;
}

// Ham nhap so thuc (double) trong khoang [min, max]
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

		// Xu ly phan nguyen va phan thap phan
		for(int i = 0; buffer[i]; i++){

			int t = checkChar(buffer[i], buffer, i);

			if(buffer[i] == '.'){
				if(dot_seen){  // Khong cho phep nhieu dau cham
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

// Ham nhap chuoi ky tu voi rang buoc do dai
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

		// Kiem tra ky tu hop le (khong chua ky tu dac biet, space o dau/cuoi)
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

		// Kiem tra do dai chuoi
		int len = strlen(string);
		if(len < minLen || len > maxLen){
			printf("Vui long nhap lon hon %d ky tu va toi da %d ky tu!\n", minLen, maxLen);
		} else {
			break;
		}

	} while (1);
}

// Ham tim nhan vien theo ma ID
// Return: chi so nhan vien neu tim thay, -1 neu khong tim thay
int getEmployeeFromId(employeeData *arr, int currentEmployee, char *inputId){
	for(int i = 0;i < currentEmployee;i++){
		if(strcmp(arr[i].empId,inputId) == 0){
			return i;
		}
	}
	return -1;
}

// Ham kiem tra su ton tai cua ban ghi cham cong (theo ma nhan vien va ngay)
int getWorkDayIndex(workDayData *arr, int currentWorkDays, char *empId, char *date){
	for(int i = 0; i < currentWorkDays; i++){
		if(strcmp(arr[i].empId, empId) == 0 &&
		   strcmp(arr[i].date, date) == 0){
			return i;
		}
	}
	return -1;
}

// CHUC NANG 1: Them nhan vien moi
void addEmployee(employeeData *arr, int *currentEmployee) {
	if (*currentEmployee >= MAXSIZE) {
		printf("\nDanh sach nhan vien da day, khong the them moi!\n");
		return;
	}

	int i = *currentEmployee;

	// Nhap ma nhan vien (kiem tra trung lap)
	while(1){
		getString(arr[i].empId, "Nhap ID nhan vien (toi da 20 ky tu)", sizeof(arr[i].empId), 1, 20);
		if(getEmployeeFromId(arr, i, arr[i].empId) >= 0){
			printf("\nID nay da ton tai, vui long nhap lai!\n");
		} else {
			break;
		}
	}

	// Nhap thong tin nhan vien
	getString(arr[i].name, "Nhap ten nhan vien (toi da 50 ky tu)", sizeof(arr[i].name), 1, 50);
	getString(arr[i].position, "Nhap chuc vu (toi da 15 ky tu)", sizeof(arr[i].position), 1, 15);
	arr[i].baseSalary = getDouble("Nhap luong co ban (1000 - 16000)", 1000, 16000);
	arr[i].workDay = 0;  // Khoi tao so ngay lam viec = 0

	(*currentEmployee)++;
	printf("\nThem nhan vien thanh cong!\n");
}

// CHUC NANG 2: Cap nhat thong tin nhan vien (chuc vu va luong)
void editEmployee(employeeData *arr, int *currentEmployee){
	char inputId[20];

	getString(inputId, "Nhap id nhan vien muon tim(toi da 20 ky tu)", sizeof(inputId), 1, 20);

	int index = getEmployeeFromId(arr,*currentEmployee,inputId);

	if(index >= 0){
		printf("\n\nSua thong tin cua nhan vien: ");
		getString(arr[index].position, "Nhap chuc vu (toi da 15 ky tu)", sizeof(arr[index].position), 1, 15);
		arr[index].baseSalary = getDouble("Nhap luong co ban (1000 - 16000)", 1000, 16000);  
		printf("\nCap nhat thanh cong!");
	}else{
		printf("\nKhong ton tai nhan vien voi id nay");
	}
}

// CHUC NANG 3: Xoa nhan vien
void deleteEmployee(employeeData *arr, int *currentEmployee){
	char inputId[20],isAccept = 0;

	getString(inputId, "Nhap id nhan vien muon xoa(toi da 20 ky tu)", sizeof(inputId), 1, 20);

	int index = getEmployeeFromId(arr,*currentEmployee,inputId);

	if(index >= 0){
		// Xac nhan truoc khi xoa
		isAccept = getNumber("Ban co chac muon xoa nhan vien nay?(0 = huy, 1 = dong y)",0,1);
		if(isAccept){
			// Dich chuyen cac phan tu phia sau len
			for(int i = index;i < *currentEmployee - 1;i++){
				arr[i] = arr[i+1];
			}
			memset(&arr[*currentEmployee - 1], 0, sizeof(employeeData));
			--(*currentEmployee);
			printf("\nXoa nhan vien thanh cong!");
		}
	}else{
		printf("\nKhong ton tai nhan vien voi id nay");
	}
}

// CHUC NANG 4: Hien thi danh sach nhan vien (phan trang)
int viewEmployeeList(employeeData *arr, int *currentEmployee){
	int currentPage = 1;
	int employeePerPage = 5;  // Hien thi 5 nhan vien/trang
	int startPage, endPage;
	int totalPage = accomplish((float)*currentEmployee / employeePerPage);

	if(!(*currentEmployee)){
		printf("\nLoi, khong co nhan su nao!");
		return 0;
	}

	printf("\n-------------EMPLOYEE-PAGE-------------");
	printf("\nTong: %d nhan vien, Tong so trang: %d",*currentEmployee, totalPage);

	// Cho nguoi dung chon trang
	currentPage = getNumber("Nhap trang can xem: ", 1, totalPage);

	// Tinh chi so bat dau va ket thuc
	startPage = (currentPage - 1) * employeePerPage;
	endPage = startPage + employeePerPage - 1;

	if(endPage > *currentEmployee - 1){ 
		endPage = *currentEmployee - 1;
	}

	// In danh sach nhan vien trong trang
	printf("\n-------------PAGE: %d/%d-------------", currentPage, totalPage);
	for(int i = startPage; i <= endPage; i++){
		printf("\nID: %s | NAME: %s | POSITION: %s | BASESALARY: %.2lf | WORKDAYS: %d", arr[i].empId, arr[i].name, arr[i].position, arr[i].baseSalary, arr[i].workDay);
	}

	return 0;
}

// CHUC NANG 5: Tim kiem nhan vien theo ten
void findByName(employeeData *arr, int *currentEmployee){
	if (*currentEmployee == 0) {
		printf("\nDanh sach nhan vien rong!");
		return;
	}

	char inputName[100];
	int isFound = 0;
	getString(inputName,"Nhap ten nhan vien ban muon tim(toi thieu 1-50)",sizeof(inputName),1,50);

	// Tim kiem theo ten (ho tro tim kiem phu)
	for(int i = 0;i < *currentEmployee;i++){
		if(strstr(arr[i].name,inputName) != NULL){
			isFound = 1;
			printf("\nID: %s | NAME: %s | POSITION: %s | BASESALARY: %.2lf | WORKDAYS: %d", arr[i].empId, arr[i].name, arr[i].position, arr[i].baseSalary, arr[i].workDay);
		}
	}
	if(!isFound){
		printf("\nKhong tim thay ten nao trung khop!");
	}
}

// CHUC NANG 6: Sap xep nhan vien theo luong co ban (Insertion Sort)
void sortByBaseSalary(employeeData *arr, int *currentEmployee){
	int i,j,selection;
	employeeData insertionMember;

	// Cho nguoi dung chon tang dan hay giam dan
	selection = getNumber("Sap xep tang dan hay giam dan (1: Tang, 0: Giam)",0,1);

	// Sap xep tang dan
	if(selection){
		for(i = 1;i < *currentEmployee;i++){
		insertionMember = arr[i];
		j = i - 1;
			while(j >= 0 && arr[j].baseSalary > arr[j+1].baseSalary){
				arr[j+1].baseSalary = arr[j].baseSalary;
				j--;
			}
			arr[j+1] = insertionMember;
		}
	}else{  // Sap xep giam dan
		for(i = 1;i < *currentEmployee;i++){
			insertionMember = arr[i];
			j = i - 1;
			while(j >= 0 && arr[j].baseSalary < arr[j+1].baseSalary){
				arr[j+1].baseSalary = arr[j].baseSalary;
				j--;
			}
			arr[j+1] = insertionMember;	
		}
	}
	
	// Hien thi danh sach sau khi sap xep
	printf("\nSap xep thanh cong! Danh sach sau khi sap xep:");
	for(int k = 0; k < *currentEmployee; k++){
		printf("\nID: %s | NAME: %s | POSITION: %s | BASESALARY: %.2lf | WORKDAYS: %d", arr[k].empId, arr[k].name, arr[k].position, arr[k].baseSalary, arr[k].workDay);
	}
}

// CHUC NANG 7: Cham cong nhan vien
void timekeeping(workDayData *arr, int *currentWorkDays, employeeData *employees, int *currentEmployee){
	if (*currentWorkDays >= MAXSIZE) {
		printf("\nBo nho cham cong da day!\n");
		return;
	}

	int i = *currentWorkDays;
	int indexEmployee;

	printf("\n--- Cham cong nhan vien ---\n");

	// Nhap ma nhan vien (kiem tra ton tai)
	while(1){
		getString(arr[i].empId, "Nhap ID nhan vien", sizeof(arr[i].empId), 1, 20);
		indexEmployee = getEmployeeFromId(employees, *currentEmployee, arr[i].empId);

		if(indexEmployee < 0){
			printf("\nKhong tim thay nhan vien co ma: %s\n", arr[i].empId);
		} else {
			break;
		}
	}

	// Nhap ngay cham cong (kiem tra dinh dang va trung lap)
	while(1){
		getString(arr[i].date, "Nhap ngay cham cong", sizeof(arr[i].date), 1, 20);
		if(checkFormatDate(arr[i].date)){
			int exist = getWorkDayIndex(arr, *currentWorkDays, arr[i].empId, arr[i].date);
			if(exist >= 0){
				printf("\nNhan vien %s da duoc cham cong vao ngay nay roi.\n", arr[i].empId);
			} else {
				break;
			}
		}
	}

	// Mac dinh trang thai la "di lam"
    strcpy(arr[i].status,"di lam");

	// Tang so ngay lam viec cua nhan vien
	employees[indexEmployee].workDay++;

	// Tao ma giao dich tu dong (LOG001, LOG002,...)
	sprintf(arr[i].logId, "LOG%03d", i + 1);

	(*currentWorkDays)++;

	printf("\nCham cong thanh cong. Ma giao dich tu dong: %s\n", arr[i].logId);
}

// CHUC NANG 8: Xem bang cong cua nhan vien
int viewWorkDayList(workDayData *arr, int *currentWorkDays, employeeData *employees, int *currentEmployee){
	char inputId[20];

	if(!(*currentWorkDays)){
		printf("\nLoi, khong co giao dich cham cong nao!\n");
		return 0;
	}

	getString(inputId, "Nhap ID nhan vien can xem bang cong", sizeof(inputId), 1, 20);

	// Kiem tra nhan vien co ton tai khong
	int empIndex = getEmployeeFromId(employees, *currentEmployee, inputId);

	if(empIndex < 0){
		printf("\nMa nhan vien khong ton tai!");
		return 0;
	}

	// Hien thi bang cong cua nhan vien
	printf("\n-------------BANG CONG NHAN VIEN: %s-------------", inputId);
	int found = 0;
	for(int i = 0; i < *currentWorkDays; i++){
		if(strcmp(arr[i].empId, inputId) == 0){
			printf("\nLOGID: %s | DATE: %s | STATUS: %s", arr[i].logId, arr[i].date, arr[i].status);
			found = 1;
		}
	}

	if(!found){
		printf("\nNhan vien nay chua co du lieu cham cong.");
	}

	printf("\nThong bao thanh cong");

	return 0;
}

// Hien thi menu chinh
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
	int choice;
	int currentEmployee = 27;
	int currentWorkDays = 0;
	workDayData workDays[MAXSIZE];
	
	// Khoi tao danh sach nhan vien mau
	employeeData employeeList[MAXSIZE] = {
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
	};

	// Vong lap menu chinh
	do{
		menu();
		printf("\n");
		choice = getNumber("Nhap lua chon cua ban 1-9",1,9);
		switch(choice){
			case 1:
				addEmployee(employeeList, &currentEmployee);
				break;
			case 2:
				editEmployee(employeeList, &currentEmployee);
				break;
			case 3:
				deleteEmployee(employeeList, &currentEmployee);
				break;
			case 4:
				viewEmployeeList(employeeList, &currentEmployee);
				break;
			case 5:
				findByName(employeeList, &currentEmployee);
				break;
			case 6:
				sortByBaseSalary(employeeList, &currentEmployee);
				break;
			case 7:
				timekeeping(workDays, &currentWorkDays, employeeList, &currentEmployee);
				break;
			case 8:
				viewWorkDayList(workDays, &currentWorkDays, employeeList, &currentEmployee);
				break;
			case 9:
				printf("Ban da thoat chuong trinh!");
				break;
			default:
				printf("Khong co lua chon ban chon!!! Vui long chon lai");
		}
	}while(choice != 9);

    return 0;
}
