#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct nd
{
    int id;
    char fullName[20];
    float marks;
    struct nd* link;
}Record;
Record*listHead=0;
void insert_record(void);
void remove_record(void);
void display_all(void);
void delete_by_id(int);
void update_record(void);
void update_by_id(int);
void save_to_file(void);
void sort_list(void);
void reverse_list(void);
void delete_all(void);
void exit_program(void);
void main()
{
    char userChoice;
    while(1)
    {
        printf("\n\n\n");
    printf("*****STUDENT RECORD MENU*****\n");
    
    printf("a/A:add new record\n");
    printf("d/D:delete a record\n");
    printf("s/S:show the list\n");
    printf("m/M:modify a record\n");
    printf("v/V:save\n");
    printf("e/E:exit\n");
    printf("t/T:sort the list\n");
    printf("l/L:delete all the records\n");
    printf("r/R:reverse the list\n");
    printf("NOTE : DATA WILL BE STORED IN DATA NAMED FILE(when you save)\n");
    printf("Enter your choice\n");
    scanf(" %c",&userChoice);
    printf("\n\n\n");
  
    switch(userChoice)
    {
      case 'a':
      case 'A': insert_record();
          break;
      case 'd':
      case 'D': remove_record();
          break;
      case 's':
      case 'S': display_all();
          break;

      case 'm':
      case 'M': update_record();
          break;
      case 'v':
      case 'V':save_to_file();         
          break;
      case 'e':
      case 'E':exit_program();
               break;
      case 't':
      case 'T':sort_list();
         break;
      case 'r':
      case 'R':reverse_list();
               break;

        case'l':
       case'L':delete_all();
              break;

default:printf("invalid input\n");
        break;
    }
 }
}
void insert_record(void)
  {
      
      static int counter=1;
      int found=0;
      Record*newNode,*tail=listHead,*scan=listHead;  
     if(listHead!=0)
     while(tail->link!=0)
     {
     tail=tail->link;
     }
     if(found==0)
     {
     while(scan)
     {
         if(scan->fullName[0]==' ')
         {
             printf("Enter name percentage\n");
             scanf("%s %f",scan->fullName,&scan->marks);
             found=1;
             break;
         }
         else
         {
             scan=scan->link;
         }
     }
     }
     if(found==0)
     {
     newNode=malloc(sizeof(Record));
     newNode->id=counter;
     counter++;
     printf("Enter  name  percentage\n");
     scanf("%s %f",newNode->fullName,&newNode->marks);    
     if(listHead==0)
     {
         listHead=newNode;
         tail=newNode;
         newNode->link=0;
     }
     else
     {
         tail->link=newNode;
         newNode->link=0;
         tail=newNode;
     }    
  }
 }
void remove_record(void)
{
    int matchCount=0,targetId,cnt=0,co=0;
    char nameBuf[20],idx,option;
  Record*scan=listHead,*prevNode=0;
   if(listHead==0)
   {
       printf("no node found\n");
    return;
   }
  printf("What you want\n");
  printf("R/r:by roll no to delete\n");
  printf("N/n:by name to delete\n");
  printf("Enter you choice\n");
  scanf(" %c",&option);
  switch(option)
  {
      case 'n':
      case 'N':
          {
             char searchName[20];
             printf("Enter name \n");
             scanf(" %s",searchName);
             while(scan)
             {
               if(strcmp(scan->fullName,searchName)==0)
                {
                   matchCount++;
                  printf("%d %s %f\n",scan->id,scan->fullName,scan->marks);
                }
                 scan=scan->link;
             }
             scan=listHead;
             if(matchCount==0)
              {
                printf("no name available \n");
                return;
              }
              if(matchCount==1)
             {
               
                 while(scan)
                 {
                     if((strcmp(scan->fullName,searchName)==0))
                     {
                         idx=0;
                         while(scan->fullName[idx])
                         {
                             scan->fullName[idx]=' ';
                             idx++;
                         }
                         scan->marks=0;
                         printf("data deleted\n");
                         return;
                     }
                     else
                     {
                         scan=scan->link;
                     }
                 }
             }
              else
              {
                 printf("enter roll no to delete\n");
                  scanf("%d",&targetId);
                  delete_by_id(targetId);
                  printf("data deleted\n");
              }
              break;
          }

      case 'r':
      case 'R':{
                   int idx2,targetId2,cnt2=0;
                   printf("Enter  roll no\n");
                   scanf("%d",&targetId2);
                   delete_by_id(targetId2);
                   break;

               }
  }
}
void display_all(void)
{
    Record*cursor=listHead;
    if(listHead==0)
    {
        printf("no node found \n");
        return;

    }
    while(cursor)
    { if(cursor->fullName[0]==' ')
       {
            printf("%d\n",cursor->id);
       }
       else
        printf("%d %s %f\n",cursor->id,cursor->fullName,cursor->marks);
        
cursor=cursor->link;
    }
}
void delete_by_id(int targetId)
{
   if(listHead==0)
   {
       printf("no data present\n");
       return;
   }
    Record*scan=listHead;
    int cnt=0,idx=0;
    while(scan)
    {
        if(scan->id==targetId)
        {
           while(scan->fullName[idx]!='\0')
           {
               scan->fullName[idx]=' ';
               idx++;
           }
           scan->marks=0;
           break;
        }
        else
        {
        scan=scan->link;
        }
        
    }
}
void update_record(void)
{
    char option;
    int targetId,matchCount=0;
    printf("enter which record to search for modification\n");
    printf("R/r : to search rollno\n");
    printf("N/n :to search a name \n");
    printf("P/p :percentage based\n");  
    scanf(" %c",&option);

    switch(option)
    {
        case 'r':
        case 'R':{
                     Record*scan=listHead;
                     if(listHead==0)
                     {
                         printf("no data found\n");
                         break;
                     }

                     printf("enter the roll no\n");
                     scanf("%d",&targetId);
                     while(scan)
                     {
                         if(scan->id==targetId)
                         {
                          update_by_id(targetId);
                          break;
                         }

                         else
                             scan=scan->link;
                         
                     }
                     printf("%d modifed \n",targetId);
                 }
                 break;
        case 'N':
       case  'n':{
                     char nameBuf[20];
                     Record*scan=listHead;
                     printf("Enter name\n");
                     scanf("%s",nameBuf);
                     while(scan)
                     {
                        if(strcmp(scan->fullName,nameBuf)==0)
                        {
                             matchCount++;
                             printf("%d %s %f\n",scan->id,scan->fullName,scan->marks);
                        }
                        scan=scan->link;
                     }
                     scan=listHead;
                     if(matchCount==0)
                     {
                         printf("no node found\n");
                     }
                     if(matchCount==1)
                     { 
                        while(scan)
                        {
                            if(strcmp(scan->fullName,nameBuf)==0)
                            {
                                update_by_id(scan->id);
                                break;
                            }
                            else
                                scan=scan->link;

                        }
                     }
                     else
                     {
                         printf("according to which roll no you want to modify\n");
                         scanf("%d",&targetId);
                         update_by_id(targetId);
                         printf("modified\n");
                     }

                 }
                 break;
       case 'P':
       case 'p':{
                    Record*scan=listHead;   
                    float targetMarks;
                    int matchCount=0;
                    printf("Enter percentage\n");
                    scanf("%f",&targetMarks);

                    while(scan)
                    {
                        if(scan->marks==targetMarks)
                        { 
                          matchCount++;
                          printf("%d %s %f\n",scan->id,scan->fullName,scan->marks);
                        }
                        scan=scan->link;
                    }
                    scan=listHead;
                    if(matchCount==0)
                       {
                           printf("no percentage found\n");
                           return;
                       }
                    if(matchCount==1)
                    {
                        while(scan)
                        {
                            if(scan->marks==targetMarks)
                            {
                               update_by_id(scan->id);
                            }
                            else
                                scan=scan->link;
                        }
                    }
                    else
                    {
                        printf("Enter roll no\n");
                        scanf("%d",&targetId);
                        update_by_id(targetId);
                        printf("modified");
                    }

                }
                break;
       }
    
}


void update_by_id(int targetId)
{
  int option,n;
  Record*scan=listHead;
  while(scan)
  {
      if(scan->id==targetId)
      {
          printf("What you want to modify\n");
              
              printf("1)rollno\n2)name\n3)percentage\n4)everything\n");
              scanf("%d",&option);
            if(option==1)
            {
               retry:
               printf("Enter the rollo\n");
               scanf("%d",&scan->id);
                while(scan)
                {
                   if(scan->id==targetId)
                   {
                   printf("roll no should not be same\n");
                   goto retry;
                   }
                   else
                   {
                       scan=scan->link;
                   }

                }
               
                break;
            }
            else if(option==2)
           {
               printf("Enter new name\n");
               scanf("%s",scan->fullName);
               break;
           }
            else if(option==3)
            {
                printf("Enter percentage\n");
                scanf("%f",&scan->marks);
                break;
            }
            else
            {
                printf("Enter name percentages\n");
                scanf("%s %f",scan->fullName,&scan->marks);
                break;
                }
            }
       
       
      else
      {
          scan=scan->link;
      }
  }
}
  

void save_to_file()
{
    Record* scan=listHead;
    FILE*filePtr=fopen("data","w");
    if(listHead==0)
    {
        printf("no node found\n");
    }
    while(scan)
    {
         fprintf(filePtr,"%d %s %f\n",scan->id,scan->fullName,scan->marks);
         scan=scan->link;
    }
    fclose(filePtr);
}
void sort_list()
{
    char option;
    printf("N/n:sort with name\n");
    printf("P/p:sort with percentage\n");
        printf("Enter your choice\n");
    scanf(" %c",&option);

    switch(option)
    {
        case 'p':
        case 'P':
            {
           int idx,cnt=0;
      int tempId;
      char tempName[20];
      float tempMarks;
      Record*scan=listHead,*outer=listHead;
    scan=listHead;
        for(outer;outer!=NULL;outer=outer->link)
        {
            for(scan=outer->link;scan!=NULL;scan=scan->link)
            {
               if(outer->marks>scan->marks)
               {
                    tempId=outer->id;
                    outer->id=scan->id;
                    scan->id=tempId;

                 
                    strcpy(tempName,outer->fullName);
                    strcpy(outer->fullName,scan->fullName);
                    strcpy(scan->fullName,tempName);

                    tempMarks=outer->marks;
                    outer->marks=scan->marks;
                    scan->marks=tempMarks;
               }
            }
        }
       display_all();
       save_to_file();
       break;
        }
    
        case 'n':
        case 'N':
            {
                int tempId;
                char tempName[20];
                float tempMarks;
                Record*scan=listHead,*outer=listHead;
                for(outer;outer!=NULL;outer=outer->link)
                {
                    for(scan=outer->link;scan!=NULL;scan=scan->link)
                    {
                           if(strcmp(outer->fullName,scan->fullName)>0)
                           {
                                tempId=outer->id;
                     outer->id=scan->id;
                     scan->id=tempId;


                     strcpy(tempName,outer->fullName);
                     strcpy(outer->fullName,scan->fullName);
                     strcpy(scan->fullName,tempName);

                     tempMarks=outer->marks;
                     outer->marks=scan->marks;
                     scan->marks=tempMarks;
                          
                         }
                    }
                }
                display_all();
                save_to_file();
            }
            break;
}
}
void delete_all(void)
{
  Record*trail=listHead,*curr=listHead;
  while(trail)
  {
  trail=trail->link;
  listHead=curr->link;
  free(curr);
  curr=trail;
  }
  printf("all deleted\n");
}


void reverse_list(void)
{
   Record*cur=listHead,*prevNode=NULL,*nxt=listHead;
   while(nxt)
   {
       nxt=cur->link;
       cur->link=prevNode;
       prevNode=cur;
       cur=nxt;      
   }
   listHead=prevNode;
   display_all();
}
void exit_program(void)
{
    char option;
    printf("S/s Save and exxit\n");
   printf("E/e exit without save\n");
   printf("Enter the choice\n");
   scanf(" %c",&option);
    switch(option)
    {
        case 'E':
        case 'e': exit(0);
                 break;
        case 'S':
        case 's':save_to_file();
                 exit(0);
                 break;
        default:printf("command not found\n");
                break;
    }
}
