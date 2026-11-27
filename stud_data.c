#include<stdio.h>
#include<string.h>
#include<stdlib.h>
typedef struct student
{
	int rollno;
	char name[50];
	float percentage;
	struct student *next;
}SLL;
void add_record(SLL **ptr);
void delete_record(SLL **ptr);
void show_list(SLL *ptr);
void modify_record(SLL *ptr);
void save_file(SLL *ptr);
void load_file(SLL **ptr);
void sort_list(SLL *ptr);
void delete_all(SLL **ptr);
void reverse_list(SLL **ptr);
int main()
{
	SLL *headptr=0;
	char ch,ch2;
	load_file(&headptr);
	while(1)
	{
		printf("******STUDENT RECORD MENU******:\n");
		printf("a/A: Add new record\n");
		printf("d/D: Delete a record\n");
		printf("s/S: Show the list\n");
		printf("m/M: Modify a record\n");
		printf("v/V: Save records\n");
		printf("e/E: Exit\n");
		printf("t/T: Sort the list\n");
		printf("l/L: Delete all the records\n");
		printf("r/R: Reverse the list\n");
		printf("Enter your choice:\n");
		scanf(" %c",&ch);
		switch (ch)
		{
			case 'a': case 'A': add_record(&headptr);break;
			case 'd': case 'D': delete_record(&headptr);break;
			case 's': case 'S': show_list(headptr);break;
			case 'm': case 'M': modify_record(headptr);break;
			case 'v': case 'V': save_file(headptr);break;
			case 't': case 'T': sort_list(headptr);break;
			case 'l': case 'L': delete_all(&headptr);break;
			case 'r': case 'R': reverse_list(&headptr);break;
					    //case 'c': case 'C': c=count_node(headptr);
					    // printf("Total count:%d\n",c);break;
			case 'e': case 'E':
					    {
						    char c2;
						    printf("S/s: save and exit\n");
						    printf("E/e: exit without saving\n");
						    scanf("%c",&c2);
						    if(c2=='S'||c2=='s')
							    save_file(headptr);
						    free_all(&headptr);
						    printf("Existing...\n");
						    return 0;
					    }
			default: printf("Invalid choice\n");
		}
	}
}
void add_record(SLL **ptr)
{
	SLL *new=malloc(sizeof(SLL));
	printf("enter rollno,name and percentage:\n");
	scanf("%d %s %f",&new->rollno,new->name,&new->percentage);
	new->next=0;
	if(*ptr==0)
	{
		*ptr=new;
	}
	else
	{
		SLL *last=*ptr;
		while(last->next!=0)
		{

			last=last->next;
		}
		last->next=new;
	}
	printf("Added!\n");
}
void delete_record(SLL **ptr)
{
	if(*ptr==0)
	{
		printf("No record\n");
		return;
	}
	int roll;
	printf("enter roll no to delete:\n");
	scanf("%d",&roll);
	SLL *del=*ptr;
	SLL *prev=0;
	while(del!=0)
	{
		if(del->rollno==roll)
		{
			if(del==*ptr)
				*ptr=del->next;
			else
				prev->next=del->next;
			free(del);
			printf("Deleted!\n");
			return;
		}
		prev=del;
		del=del->next;
	}
	printf("Not found\n");
}
void delete_all(SLL **ptr)
{
	SLL *del=*ptr;
	while(del!=0)
	{
		*ptr=del->next;
		free(del);
		del=*ptr;
	}
	printf("All Deleted!\n");
}
void reverse_list(SLL **ptr)
{
	SLL *prev=0;
	SLL *curr=*ptr;
	SLL *next=0;
	while(curr!=0)
	{
		next=curr->next;
		curr->next=prev;
		prev=curr;
		curr=next;
	}
	*ptr=prev;
	printf("Reversed!\n");
}
int countnode(SLL *ptr)
{
	int c=0;
	while(ptr!=NULL)
	{
		c++;
		ptr=ptr->next;
	}
	return c;
}
void show_list(SLL *ptr)
{
	if(ptr==NULL)
	{
		printf("No records\n");
		return;
	}
	printf("Roll\tName\tpercentage\n");
	while(ptr!=NULL)
	{
		printf("%d\t%s\t%.2f\n",ptr->rollno,ptr->name,ptr->percentage);
		ptr=ptr->next;
	}
}
void sort_list(SLL *ptr)
{
	if(ptr==0)
	{
		printf("No student records available\n");
		return;
	}
	char ch;
	printf("N/n: sort with name\n");
	printf("P/p: sort with percentage\n");
	scanf("%c",&ch);
	int i,j,c=countnode(ptr);
	SLL *p1=ptr, *p2,t;
	for(i=0;i<c-1;i++)
	{
		p2=p1->next;
		for(j=0;j<c-1-i;j++)
		{
			int swap=0;
			if(ch=='N'||ch=='n')
			{
				if(strcmp(p1->name,p2->name)>0)
					swap=1;
			}
			else
			{
				if(p1->percentage < p2->percentage)
					swap=1;
			}
			if(swap)
			{
				t.rollno=p1->rollno;
				strcpy(t.name,p1->name);
				t.percentage=p1->percentage;

				p1->rollno=p2->rollno;
				strcpy(p1->name,p2->name);
				p1->percentage=p2->percentage;

				p2->rollno=t.rollno;
				strcpy(p2->name,t.name);
				p2->percentage=t.percentage;
			}
			p2=p2->next;
		}
		p1=p1->next;
	}
	printf("sorted succesfully\n");
}
void modify_record(SLL *temp)
{
	int rno;
	if(temp==0)
	{
		printf("no record found:\n");
		return;
	}
	printf("enter rollno to modify:\n");
	scanf("%d",&rno);
	while(temp!=0)
	{
		if(temp->rollno==rno)
		{
			printf("Enter New Name:\n");
			scanf("%s",temp->name);
			printf("Enter New Percentage:\n");
			scanf("%f",&temp->percentage);
			getchar();
			printf("Modified!\n");
			return;
		}
		temp=temp->next;
	}
	printf("Roll nonot found:\n");
}
void save_file(SLL *ptr)
{
	FILE *fp=fopen("student.dat","w");
	while(ptr!=0)
	{
		fprintf(fp,"%d %s %f\n",ptr->rollno,ptr->name,ptr->percentage);
		ptr=ptr->next;
	}
	fclose(fp);
	printf("saved!\n");
}
void load_file(SLL **ptr)
{
	FILE *fp=fopen("student.dat","r");
	if(fp==0)
		return;
	while(1)
	{
		SLL *n=malloc(sizeof(SLL));
		if(fscanf(fp,"%d %s %f",&n->rollno,n->name,&n->percentage)==EOF)
		{
			free(n);
			break;

		}
		n->next=0;
		if(*ptr==0) 
			*ptr=n;
		else
		{
			SLL *p=*ptr;
			while(p->next!=0)
				p=p->next;
			p->next=n;
		}
	}
	fclose(fp);
}
void free_all(SLL **ptr)
{
	SLL *p=*ptr;
	while(p!=0)
	{
		SLL *t=p;
		p=p->next;
		free(t);
	}
	*ptr=0;
}

