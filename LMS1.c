#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct bd{
	int book_id;
	char book[50];
	char auther[50];
	int a_qty;
	int t_qty;
	struct bd*next;
}BD;

typedef struct md{
	int issue_id;
	int book_id;
	char book[50];
	int member_id;
	char name[50];
	char date[20];
	char date2[20];
	char date1[20];
	int fine;
	struct md*next;
}MD;

void add_fun(BD**);
void add(BD**);
void del(BD**);
void book_list(BD*);
void save(BD*,MD*);
void file(BD**);
void file1(MD**);
int line(void);
int line1(void);
void update(BD**);
void search(BD**);
void issue_book(BD*,MD**);
void ret_book(BD*,MD*);
void list_issued_books(MD*);
char* due_date(char*);
int fine_date(char *dptr,char *rptr);
void exit_fun(BD*,MD*);
int pay_fine(MD*,int);
void show(MD *mptr,int);

int main(){
	char ch,ch1;
	BD*bptr=0;
	MD*mptr=0;
	FILE*fb=fopen("book.txt","r");
	FILE*fm=fopen("member.txt","r");
	ch=fgetc(fb);
	ch1=fgetc(fm);
	rewind(fb);
	rewind(fm);
	if(ch=='1')
	file(&bptr);
	if(ch1=='4')
	file1(&mptr);

	while(1){
		printf( 	"+----------------------------------------+\n"
				"|         Book Management Menu           |\n"
				"+----------------------------------------+\n"
				"| 1. Add New Book                        |\n"
				"| 2. Update Book Details                 |\n"
				"| 3. Remove Book                         |\n"
				"| 4. Search Book                         |\n"
				"| 5. View All Books                      |\n"
				"| 6. Issue Book                          |\n"
				"| 7. Return Book                         |\n"
				"| 8. List Issued Books                   |\n"
				"| 9. Save                                |\n"
				"| 10. Exit                               |\n"
				"+----------------------------------------+\n");

		int op;
		printf("\nEnter your Choice: ");
		scanf("%d",&op);
		printf("\n");
		switch(op){
			case 1:add_fun(&bptr);break;
			case 2:update(&bptr);break;
			case 3:del(&bptr);break;
			case 4:search(&bptr);break;
			case 5:book_list(bptr);break;
			case 6:issue_book(bptr,&mptr);break;
			case 7:ret_book(bptr,mptr);break;
			case 8:list_issued_books(mptr);break;
			case 9:save(bptr,mptr);break;
			case 10:exit_fun(bptr,mptr);return 0;       
			default:printf("\nSelect valid option\n");return 0;
		}
	}
}

void exit_fun(BD*bptr,MD*mptr){
char op;
printf("do you whant to save (y/n) ?\n");
scanf(" %c",&op);
if(op=='y'||op=='Y')
save(bptr,mptr);
return;
}

void show(MD *mptr,int member_id){
MD *list = mptr;
if(list!=NULL){			
		printf("+-----------------------------------------------------------------------------------------------+\n");
		printf("|I.ID	|B.ID	|Book	|M.ID	|Member	|I.Date		|D.Date		|R.Date		|Fine	|\n");
		printf("+-----------------------------------------------------------------------------------------------+\n");
		while(list!=0){
				if (list->member_id == member_id){
			printf("|%d	|%d	|%s	|%d	|%s	|%s	|%s	|%s	|%d	|\n",list->issue_id,list->book_id,list->book,list->member_id,list->name,list->date,list->date2,list->date1,list->fine);
}
			list=list->next;
		}
		printf("+-----------------------------------------------------------------------------------------------+\n");		
	}
}

void ret_book(BD *bptr, MD *mptr){
    BD *temp = bptr;
    MD *temp1 = mptr;
    int book_id;
    int member_id;
    int issue_id;
    char date[20];
    
printf("\nEnter Member ID: ");
    scanf("%d", &member_id);
	show(temp1,member_id);	
printf("\nEnter Issue ID: ");
    scanf("%d", &issue_id);

	temp1 = mptr;

    while (temp1 != NULL){
        if ((temp1->issue_id == issue_id)&&(temp1->member_id == member_id)){     
            strcpy(temp1->date1, __DATE__);
	    book_id=temp1->book_id;
            temp1->fine = fine_date(temp1->date, temp1->date1);
		if(temp1->fine!=0){
			printf("\nMember has fine due %d \n\n",temp1->fine);
			printf("\nBook return successfully\n");
			break;
		}
		printf("\nBook return successfully\n");
            break;
        }
        temp1 = temp1->next;
    }
    while (temp != NULL){
        if (temp->book_id == book_id){
            if (temp->t_qty != temp->a_qty)
                temp->a_qty++;
            else
                printf("\n No Book to return\n");
            break;
        }
        temp = temp->next;
    }   
}

int fine_date(char *iptr, char *rptr){
if(strcmp(iptr,rptr)==0)
	return 0;
    char month_str[4];
    int date, year;
    char q[20];

    if (sscanf(iptr, "%3s %d %d", month_str, &date, &year) != 3)
        return 0;

    const char *month[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};

    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};

    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        days[1] = 29;

    int k = -1;
    for (int i = 0; i < 12; i++){
        if (strcmp(month_str, month[i]) == 0){
            k = i;
            break;
        }
    }
    if (k == -1) return 0;

    int l = 365, n = 0;

    while (l--){
        date++;
        if (date > days[k]){
            date = 1;
            k++;
            if (k == 12){
                k = 0;
                year++;
                days[1] = ((year % 4 == 0 && year % 100 != 0) ||(year % 400 == 0)) ? 29 : 28;
		}
        }
        sprintf(q, "%s %2d %d", month[k], date, year);

        if (strcmp(q, rptr) == 0)
            break;
        n++;
    }
    if (n <= 7)
        return 0;
    return (n - 7) * 10;
}

char* due_date(char *ptr){
    char month_str[4];
    int date, year;
    char *p =ptr;
    char *q = p;
    if (sscanf(p, "%3s %d %d", month_str, &date, &year) != 3)
        return NULL;
    const char *month[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};

    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        days[1] = 29;

    int k = -1;
    for (int i = 0; i < 12; i++) {
        if (strcmp(month_str, month[i]) == 0) {
            k = i;
            break;
        }
    }
    if (k == -1) return NULL;
    int l = 6;
    while (l > 0) {
        date++;
        if (date > days[k]) {
            date = 1;
            k++;
            if (k == 12) {
                k = 0;
                year++;
                days[1] = ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) ? 29 : 28;
            }
        }
        l--;
    }
    sprintf(q, "%s %d %d", month[k], date, year);
    return q;
}
void list_issued_books(MD*ptr){
if(ptr==NULL){
printf("No record found\n");
return;
}
	if(ptr!=NULL){
		printf("+-----------------------------------------------------------------------------------------------+\n");
		printf("|I.ID	|B.ID	|Book	|M.ID	|Member	|I.Date		|D.Date		|R.Date		|Fine	|\n");
		printf("+-----------------------------------------------------------------------------------------------+\n");
		while(ptr!=0){
			printf("|%d	|%d	|%s	|%d	|%s	|%s	|%s	|%s	|%d	|\n",ptr->issue_id,ptr->book_id,ptr->book,ptr->member_id,ptr->name,ptr->date,ptr->date2,ptr->date1,ptr->fine);
			ptr=ptr->next;
		}
		printf("+-----------------------------------------------------------------------------------------------+\n\n");
	}	
}

int pay_fine(MD*ptr,int member_id){
int sum=0;
while (ptr != 0)
    {
        if (ptr->member_id == member_id)
        {
            sum+=ptr->fine;
        }
        ptr = ptr->next;
    }
	
		return sum;
		
}


void issue_book(BD*bptr,MD**mptr){
	BD*temp=bptr;
	MD*temp1=(MD*)malloc(sizeof(MD));
	printf("\nEnter Book ID: ");
	scanf("%d",&temp1->book_id);
	printf("Enter Member ID: ");
	scanf("%d",&temp1->member_id);
	int fine=pay_fine(*mptr,temp1->member_id);
		if(fine>2000){
			printf("\nMember has to pay pending fine amount %d to issue book\n\n",fine);
			return;
		}
	printf("\nEnter Member Name: ");
	scanf("%s",temp1->name);
	
	MD *prev = *mptr;
	
	if (prev == NULL) {
		temp1->issue_id = 4001;
	}

	else {
		while (prev->next != NULL) {
			if (prev->issue_id + 1 < prev->next->issue_id) {
				temp1->issue_id = prev->issue_id + 1;
				break;
			}
			prev = prev->next;
		}

		if (prev->next == NULL)
			temp1->issue_id = prev->issue_id + 1;
	}

	while(temp != NULL){
		if(temp->book_id==temp1->book_id){
			if(temp->a_qty!=0){
				temp->a_qty-=1;
				strcpy(temp1->book,temp->book);				
				strcpy(temp1->date,__DATE__);
				char*p=due_date(temp1->date);
				strcpy(temp1->date2,p);
				strcpy(temp1->date,__DATE__);
				strcpy(temp1->date1,"--- -- ----");
			}
			else
				printf("\n Book is not available\n");								

		}
		temp=temp->next;
	}
	if(*mptr==0)
	{
		temp1->next=*mptr;
		*mptr=temp1;
	}
	else
	{
		MD *last1=*mptr;
		while(last1->next!=0)
			last1=last1->next;

		temp1->next=last1->next;
		last1->next=temp1;
	}
printf("\n+---------------------------------------+\n");
printf("|Field		|Description		|\n");
printf("+---------------------------------------+\n");
printf("|Issue ID	|%d			|\n",temp1->issue_id);
printf("|Book ID	|%d			|\n",temp1->book_id);
printf("|User ID	|%d			|\n",temp1->member_id);
printf("|User Name	|%s			|\n",temp1->name);
printf("|Issue Date	|%s		|\n",temp1->date);
printf("|Due Date	|%s		|\n",temp1->date2);
printf("|Return Date	|%s		|\n",temp1->date1);
printf("+---------------------------------------+\n\n");


printf("Book issued successfully\n\n");


}
void add_fun(BD **ptr) {
    char op;
    do {
        add(ptr);
        printf("\nDo you want to add more (y/n): ");
        scanf(" %c", &op);
        printf("\n");
    } while (op == 'y' || op == 'Y');
}


void add(BD **ptr) {

    BD *temp = (BD*)malloc(sizeof(BD));
    if (!temp) {
        printf("Memory allocation failed\n");
        return;
    }

    temp->next = NULL;       
    temp->book_id = 0;       

    printf("\nEnter Book Name: ");
    scanf("%49s", temp->book);

    printf("\nEnter Author Name: ");
    scanf("%49s", temp->auther);

    printf("\nEnter Book Count: ");
    scanf("%d", &temp->t_qty);

    temp->a_qty = temp->t_qty;

    BD *prev = *ptr;

    
    if (prev == NULL) {
        temp->book_id = 101;
    } else {
        while (prev->next != NULL) {
            if (prev->book_id + 1 < prev->next->book_id) {
                temp->book_id = prev->book_id + 1;
                break;
            }
            prev = prev->next;
        }

        if (temp->book_id == 0)  
            temp->book_id = prev->book_id + 1;
    }


    if (*ptr == NULL || temp->book_id < (*ptr)->book_id) {
        temp->next = *ptr;
        *ptr = temp;
    } else {
        BD *last = *ptr;
        while (last->next != NULL && last->next->book_id < temp->book_id) {
            last = last->next;
        }
        temp->next = last->next;
        last->next = temp;
    }

printf("\n+---------------------------------------+\n");
printf("|Field		|Description		|\n");
printf("+---------------------------------------+\n");
printf("|Book ID	|%d			|\n",temp->book_id);
printf("|Title		|%s			|\n",temp->book);
printf("|Author		|%s			|\n",temp->auther);
printf("|Quantity	|%d			|\n",temp->a_qty);
printf("+---------------------------------------+\n\n");

    printf("Data added successfully\n\n");
}


void del(BD**ptr){
	int book_id;
	char op;
	int flag=0;
	BD *prev,*temp;
	while(1){

abc:		printf( 	"+---------------------------+\n"
				"|        Remove Book        |\n"
				"+---------------------------+\n"
				"| A. By Book ID             |\n"
				"| B. By Book Name           |\n"
				"| D. Back to Main Menu      |\n"
				"+---------------------------+\n\n");
		printf("Enter Your Choice: ");
		scanf(" %c",&op);
		temp=*ptr;
		prev=NULL;

		if(op=='b'||op=='B'){
			char book[50];
			printf("\nEnter Name to Delete: ");
			scanf("%s",book);
			printf("+-------------------------------------------------------+\n");
			printf("|ID	|Book		|Auther		|qty		|\n");
			printf("+-------------------------------------------------------+\n");
			while(temp != NULL){
				if(strcmp(temp->book,book)==0){
					printf("|%d	|%s		|%s		|%d		|\n",temp->book_id,temp->book,temp->auther,temp->t_qty);
				temp->a_qty=temp->t_qty;
					flag=1;
				}
				prev=temp;
				temp=temp->next;
			}
			if(flag==1){
				printf("+-------------------------------------------------------+\n");
				printf("\nEnter Book ID to Verify:");
				goto abs;
			}
			if(flag==0)
				printf("Book not found");		
		}



		else if(op=='a'||op=='A'){		
			printf("\nEnter Book ID Delete: ");
abs:		scanf("%d",&book_id);
		temp=*ptr;
		flag==0;
		prev=NULL;
		while(temp!=0){
			if(temp->book_id==book_id){
printf("\n+---------------------------------------+\n");
printf("|Field		|Description		|\n");
printf("+---------------------------------------+\n");
printf("|Book ID	|%d			|\n",temp->book_id);
printf("|Title		|%s			|\n",temp->book);
printf("|Author		|%s			|\n",temp->auther);
printf("|A.Quantity	|%d			|\n",temp->a_qty);
printf("|T.Quantity	|%d			|\n",temp->t_qty);
printf("+---------------------------------------+\n\n");
				flag==1;
				printf("\nDelete ? (y/n)\n");
				scanf(" %c",&op);
				
				if (op == 'n' || op == 'N'){
					printf("\nData is not deleted\n");
					goto abc;
				}
				if(temp==*ptr)
					*ptr=temp->next;
				else
					prev->next=temp->next;
				if (op == 'y' || op == 'Y'){
					printf("\nData deleted successfully\n");
					free(temp);
					temp=NULL;
				}
			}
			else{
				prev=temp;
				temp=temp->next;
			}
		}
		if(flag==0)
			printf("Book not found");


		}
		else if (op == 'd' || op == 'D') break;
		else
			printf("\nSelect valid option\n");
	}
	printf("\n");	
}

void book_list(BD*ptr){
if(ptr==NULL){
printf("No record found\n");
return;
}

	if(ptr!=NULL){
					printf("+-------------------------------------------------------+\n");
					printf("|ID	|Book		|Auther		|qty		|\n");
					printf("+-------------------------------------------------------+\n");
		while(ptr!=0){
			printf("|%d	|%s		|%s		|%d		|\n",ptr->book_id,ptr->book,ptr->auther,ptr->a_qty);
			ptr=ptr->next;
		}
		printf("+-------------------------------------------------------+\n\n");

	}
	
}

void save(BD*bptr,MD*mptr){
	FILE*fb=fopen("book.txt","w");
	FILE*fm=fopen("member.txt","w");
	while(bptr!=0){
		fprintf(fb,"%d %s %s %d %d\n",bptr->book_id,bptr->book,bptr->auther,bptr->a_qty,bptr->t_qty);
		bptr=bptr->next;
	}
	while(mptr!=0){
		fprintf(fm,"%d %d %s %d %s %s %s %s %d\n",mptr->issue_id,mptr->book_id,mptr->book,mptr->member_id,mptr->name,mptr->date,mptr->date2,mptr->date1,mptr->fine);
		mptr=mptr->next;
	}
	fclose(fb);
	fclose(fm);
	printf("\nData saved successfully\n");
}
void file(BD**ptr){

	int i,c=line();
	BD**arr=(BD**)malloc(c*sizeof(BD*));
	FILE*fp=fopen("book.txt","r");
	for(i=0;i<c; i++){
		arr[i]=(BD*)malloc(sizeof(BD));
		fscanf(fp,"%d %s %s %d %d",&arr[i]->book_id,arr[i]->book,arr[i]->auther,&arr[i]->a_qty,&arr[i]->t_qty);
	}
	for (i = 0; i < c - 1; i++)
		arr[i]->next = arr[i + 1];
	arr[c - 1]->next = NULL;
	*ptr = arr[0];

	free(arr);
	fclose(fp);
	arr=NULL;	
}
void file1(MD**ptr){

	int i,c=line1();
	MD**arr=(MD**)malloc(c*sizeof(MD*));
	FILE*fp=fopen("member.txt","r");
	for(i=0;i<c; i++){
		arr[i]=(MD*)malloc(sizeof(MD));
		fscanf(fp,"%d %d %s %d %s %11[^\n] %11[^\n] %11[^\n] %d",&arr[i]->issue_id,&arr[i]->book_id,arr[i]->book,&arr[i]->member_id,arr[i]->name,arr[i]->date,arr[i]->date2,arr[i]->date1,&arr[i]->fine);
	}
	for (i = 0; i < c - 1; i++)
		arr[i]->next = arr[i + 1];
	arr[c - 1]->next = NULL;
	*ptr = arr[0];

	free(arr);
	fclose(fp);
	arr=NULL;	
}

int line(){
	char ch;
	int count=0;
	FILE*fp=fopen("book.txt","r");
	while((ch=fgetc(fp))!=EOF)
		if(ch=='\n')
			count++;
	fclose(fp);
	return count;

}
int line1(){
	char ch;
	int count=0;
	FILE*fp=fopen("member.txt","r");
	while((ch=fgetc(fp))!=EOF)
		if(ch=='\n')
			count++;
	fclose(fp);
	return count;

}

void update(BD**ptr){
	
	char op;
	int book_id;
	int qty;
	char book[50];
	char auther[50];

	BD*temp;
	while(1){
		printf(		"+---------------------------+\n"
				"|   Update Book Details     |\n"
				"+---------------------------+\n"
				"| A. By Book ID             |\n"
				"| B. By Book Name           |\n"
				"| D. Back to Main Menu      |\n"
				"+---------------------------+\n");



		printf("\nEnter Your Choice: ");
		scanf(" %c",&op);
		printf("\n");
		temp=*ptr;
		if(op=='a'||op=='A'){
			if(temp==NULL){
				printf("\nThere is no data to maodify\n");
			}
			printf("Enter Book ID to Search: ");
abc:					scanf("%d",&book_id);
					while(temp != NULL){
						if(temp->book_id==book_id){
printf("\n+---------------------------------------+\n");
printf("|Field		|Description		|\n");
printf("+---------------------------------------+\n");
printf("|Book ID	|%d			|\n",temp->book_id);
printf("|Title		|%s			|\n",temp->book);
printf("|Author		|%s			|\n",temp->auther);
printf("|A.Quantity	|%d			|\n",temp->a_qty);
printf("|T.Quantity	|%d			|\n",temp->t_qty);
printf("+---------------------------------------+\n\n");

							goto xyz;
						}
						temp=temp->next;
					}
		}
		else if(op=='b'||op=='B'){
			if(temp==NULL){
				printf("\nThere is no data to maodify\n");
			}
			printf("Enter Book to Search: ");
			scanf("%s",book);
					
			while(temp != NULL){
				if( strcmp(temp->book,book)==0){
					break;
				}
				temp=temp->next;
			}
printf("\n+---------------------------------------+\n");
printf("|Field		|Description		|\n");
printf("+---------------------------------------+\n");
printf("|Book ID	|%d			|\n",temp->book_id);
printf("|Title		|%s			|\n",temp->book);
printf("|Author		|%s			|\n",temp->auther);
printf("|A.Quantity	|%d			|\n",temp->a_qty);
printf("|T.Quantity	|%d			|\n",temp->t_qty);
printf("+---------------------------------------+\n\n");
			temp=*ptr;
			printf("\nEnter Book ID to Verify\n");
			goto abc;
		}

xyz:			if(op=='a'||op=='A'||op=='b'||op=='B'){
				temp=*ptr;
						
				while(temp != NULL){
					if( temp->book_id==book_id){
						printf("\nUse Ctrl+D to Skip\n\n");
						
						printf("Enter the new Book ID: ");
						scanf("%d",&book_id);
						temp->book_id=book_id;
						printf("\n");
						printf("Enter the new Book: ");
						scanf("%s",book);
						strcpy(temp->book,book);
						printf("\n");						
						printf("Enter the new Auther: ");
						scanf("%s",auther);
						strcpy(temp->auther,auther);
						printf("\n");						
						printf("Enter the new Qty: ");
						temp->a_qty=temp->t_qty-temp->a_qty;
						scanf("%d",&qty);						
						temp->t_qty=qty;
						temp->a_qty=temp->t_qty-temp->a_qty;
						printf("\n");
						
						break;
					}
					temp=temp->next;
				}
printf("\n+---------------------------------------+\n");
printf("|Field		|Description		|\n");
printf("+---------------------------------------+\n");
printf("|Book ID	|%d			|\n",temp->book_id);
printf("|Title		|%s			|\n",temp->book);
printf("|Author		|%s			|\n",temp->auther);
printf("|A.Quantity	|%d			|\n",temp->a_qty);
printf("|T.Quantity	|%d			|\n",temp->t_qty);
printf("+---------------------------------------+\n\n");

printf("Book details updated successfully\n\n");

			}
			else if (op == 'd' || op == 'D') break;
			else
				printf("\nSelect valid option\n");

	}
}

void search(BD**ptr){
	char op;
	int book_id;
	int qty;
	char book[50];
	char auther[50];

	BD*temp;
	while(1){
		printf(		"+---------------------------+\n"
				"|   Search Book Details     |\n"
				"+---------------------------+\n"
				"| A. By Book ID             |\n"
				"| B. By Book Name           |\n"
				"| C. By Author Name         |\n"
				"| D. Back to Main Menu      |\n"
				"+---------------------------+\n");



		printf("\nEnter Your Choice: ");
		scanf(" %c",&op);
		temp=*ptr;
		if(op=='a'||op=='A'){
			if(temp==NULL){
				printf("\nThere is no data to maodify\n");
			}
			printf("Enter Book ID to Search: ");
abc:					scanf("%d",&book_id);
					while(temp != NULL){
						if(temp->book_id==book_id){
						break;

						}
						temp=temp->next;
					}
printf("\n+---------------------------------------+\n");
printf("|Field		|Description		|\n");
printf("+---------------------------------------+\n");
printf("|Book ID	|%d			|\n",temp->book_id);
printf("|Title		|%s			|\n",temp->book);
printf("|Author		|%s			|\n",temp->auther);
printf("|Quantity	|%d			|\n",temp->a_qty);
printf("+---------------------------------------+\n\n");
		}



		else if(op=='b'||op=='B'){
			if(temp==NULL){
				printf("\nThere is no data to maodify\n");
			}
			printf("Enter Book to Search: ");
			scanf("%s",book);
			while(temp != NULL){
				if( strcmp(temp->book,book)==0){
					break;
				}
				temp=temp->next;
			}
printf("\n+---------------------------------------+\n");
printf("|Field		|Description		|\n");
printf("+---------------------------------------+\n");
printf("|Book ID	|%d			|\n",temp->book_id);
printf("|Title		|%s			|\n",temp->book);
printf("|Author		|%s			|\n",temp->auther);
printf("|Quantity	|%d			|\n",temp->a_qty);
printf("+---------------------------------------+\n\n");
			temp=*ptr;
			printf("\nEnter Book ID to Verify\n");
			goto abc;
		}
		else if(op=='c'||op=='C'){
			if(temp==NULL){
				printf("\nThere is no data to maodify\n");
			}
			printf("Enter Author name to Search: ");
			scanf("%s",auther);
			while(temp != NULL){
				if( strcmp(temp->auther,auther)==0){
					break;
				}
				temp=temp->next;
			}
printf("\n+---------------------------------------+\n");
printf("|Field		|Description		|\n");
printf("+---------------------------------------+\n");
printf("|Book ID	|%d			|\n",temp->book_id);
printf("|Title		|%s			|\n",temp->book);
printf("|Author		|%s			|\n",temp->auther);
printf("|Quantity	|%d			|\n",temp->a_qty);
printf("+---------------------------------------+\n\n");
			temp=*ptr;
			printf("\nEnter Book ID to Verify\n");
			goto abc;
		}
		else if (op == 'd' || op == 'D') break;
		else
			printf("\nSelect valid option\n");

	}
}
