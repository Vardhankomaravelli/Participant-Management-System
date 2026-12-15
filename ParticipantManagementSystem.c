#include<stdio.h>
#include<string.h>
#define max_participants 100
#define max_rooms 50
#define max_sessions 50
#define max_payments 150
#define namelen 50
#define emaillen 50
#define phlen 15
#define afflen 50
#define catlen 20
#define translen 30
#define roomlen 10
#define foodlen 20
#define speclen 50
#define sessionlen 30
#define maxenrol 5
#define maxroomcap 3
#define maxsessioncap 100
#define YES 1
#define NO 0
#define PAID 1
#define PENDING 0
#define SUCCESS 1
#define FAIL 0
struct participant
{
    char name[namelen];
    char email[emaillen];
    char phone[phlen];
    char affiliation[afflen];
    char category[catlen];
    int payment_status;
    float amount;
    char trans[translen];
    int accom;
    char room[roomlen];
    char food[foodlen];
    char special[speclen];
    char sessions[maxenrol][sessionlen];
    int checkin;
    int active;
};
struct room
{
    char roomID[roomlen];
    int capacity;
    int occupied;
    char emails[maxroomcap][emaillen];
    char gender[10];
};
struct session
{
    char name[sessionlen];
    int max;
    char emails[maxsessioncap][emaillen];
};
struct payment_log
{
    char email[emaillen];
    float amount;
    char trans[translen];
    int status;
};
void initialise_participants(struct participant p[],int n)
{
    for(int i=0;i<n;i++)
    {
        p[i].email[0]='\0';
        p[i].active=NO;
        p[i].payment_status=PENDING;
        p[i].room[0]='\0';
        p[i].checkin=NO;
        for(int j=0;j<maxenrol;j++)
        {
            p[i].sessions[j][0]='\0';
        }
    }
}
void initialise_rooms(struct room r[],int n)
{
    char block;
    int num;
    for(int i=0;i<n;i++)
    {
        block = 'A' + (i/10);
        num = i%10;
        r[i].roomID[0] = block;
        r[i].roomID[1] = num + '0';
        r[i].roomID[2] = '\0';
        r[i].capacity=3;
        r[i].occupied=0;
        r[i].gender[0]='\0';
        for(int j=0;j<maxroomcap;j++)
        {
            r[i].emails[j][0]='\0';
        }
    }
}
void initialise_sessions(struct session s[],int n)
{
    for(int i=0;i<n;i++)
    {
        s[i].name[0]='\0';
        s[i].max=maxsessioncap;
        for(int j=0;j<maxsessioncap;j++)
        {
            s[i].emails[j][0]='\0';
        }
    }
}
void initialise_payments(struct payment_log p[],int n)
{
    for(int i=0;i<n;i++)
    {
        p[i].email[0]='\0';
        p[i].amount=0;
        p[i].trans[0]='\0';
        p[i].status=PENDING;
    }
}
int findparticipant(struct participant p[],int n,char email[])
{
    int index = -1;
    for(int i=0;i<n;i++)
    {
        if(strcmp(p[i].email,email)==0 && p[i].active==YES && index == -1)
        {
            index = i;
        }
    }
    return index;
}
int findsession(struct session s[],int n,char name[])
{
    int index = -1;
    for(int i=0;i<n;i++)
    {
        if(strcmp(s[i].name,name)==0 && index == -1)
        {
            index = i;
        }
    }
    return index;
}
int count_sessions(struct participant p)
{
    int c=0;
    for(int i=0;i<maxenrol;i++)
    {
        if(p.sessions[i][0]!='\0')
        {
            c++;
        }
    }
    return c;
}
int compare_participants(struct participant a, struct participant b)
{
    int ret_val;
    if(a.payment_status != b.payment_status)
    {
        ret_val = b.payment_status - a.payment_status;
    }
    else
    {
        ret_val = strcmp(a.name, b.name);
    }
    return ret_val;
}
void merge(struct participant p[], int l, int m, int r)
{
    struct participant temp[max_participants];
    int i = l;
    int j = m + 1;
    int k = l;
    while(i <= m && j <= r)
    {
        if(compare_participants(p[i], p[j]) <= 0)
            temp[k++] = p[i++];
        else
            temp[k++] = p[j++];
    }
    while(i <= m)
        temp[k++] = p[i++];

    while(j <= r)
        temp[k++] = p[j++];

    for(i = l; i <= r; i++)
        p[i] = temp[i];
}
void merge_sort(struct participant arr[], int left, int right)
{
    if(left < right)
    {
        int mid = (left + right) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}
int Register_Participant(struct participant p[],int *count)
{
    int status = SUCCESS;
    if(*count>=max_participants)
    {
        printf("Participant limit exceeded\n");
        status = FAIL;
    }
    else
    {
        int i=-1;
        int flag = 0;
        for(int j=0;j<max_participants && flag == 0;j++)
        {
            if(p[j].active==NO)
            {
                i=j;
                flag =1;
            }
        }
        if(i==-1)
        {
            printf("No space available\n");
            status = FAIL;
        }
        else
        {
            printf("Enter Full Name: ");
            scanf("%s",p[i].name);
            printf("Enter Email (unique): ");
            scanf("%s",p[i].email);
            for(int k=0;k<max_participants;k++)
            {
                if(strcmp(p[k].email,p[i].email)==0 && p[k].active==YES)
                {
                    printf("Email already exists\n");
                    status = FAIL;
                }
            }
            if(status == SUCCESS)
            {
                printf("Enter Phone Number: ");
                scanf("%s",p[i].phone);
                printf("Enter Affiliation: ");
                scanf("%s",p[i].affiliation);
                printf("Enter Category (student/faculty/industry): ");
                scanf("%s",p[i].category);
                printf("Enter Food Preference (veg/nonveg/jain/custom): ");
                scanf("%s",p[i].food);
                printf("Enter Special Request: ");
                scanf("%s",p[i].special);
                printf("Accommodation Required (1-YES / 0-NO): ");
                scanf("%d",&p[i].accom);
                p[i].active=YES;
                (*count)++;
                printf("Successfully Registered\n");
                merge_sort(p,0,*count-1);
            }
        }
    }
    return status;
} 
int Update_Payment(struct participant p[],int n,struct payment_log pay[],int *pc,char email[])
{
    int status = SUCCESS;
    int i=findparticipant(p,n,email);
    if(i==-1)
    {
        printf("Participant not found\n");
        status = FAIL;
    }
    else
    {
        printf("Enter Amount Paid: ");
        scanf("%f",&p[i].amount);
        printf("Enter Transaction Reference: ");
        scanf("%s",p[i].trans);
        p[i].payment_status=PAID;
        strcpy(pay[*pc].email,email);
        pay[*pc].amount=p[i].amount;
        strcpy(pay[*pc].trans,p[i].trans);
        pay[*pc].status=PAID;
        (*pc)++;
        printf("Payment Updated Successfully\n");
        return status;
    }
}
int Allocate_Accommodation(struct participant p[],int n,struct room r[],int m,char email[])
{
    int status = SUCCESS;
    int found = 0;
    int i=findparticipant(p,n,email);
    if(i==-1)
    {
        printf("Participant not found\n");
        status = FAIL;
    }
    else if(p[i].accom==NO)
    {
        printf("Accommodation not requested\n");
        status = FAIL;
    }
    else
    {
        char roomid[roomlen];
        printf("Enter Room ID(example:A0): ");
        scanf("%s",roomid);
        for(int j=0;j<m && found == 0;j++)
        {
            if(strcmp(r[j].roomID,roomid)==0)
            {
                found = 1;
                if(r[j].occupied>=r[j].capacity)
                {
                    printf("Room Full\n");
                    status = FAIL;
                }
                else
                {
                    char g[10];
                    printf("Enter Gender (male/female): ");
                    scanf("%s",g);

                    if(r[j].occupied==0 || strcmp(r[j].gender,g)==0)
                    {
                        strcpy(r[j].emails[r[j].occupied],email);
                        strcpy(r[j].gender,g);
                        r[j].occupied++;
                        strcpy(p[i].room,roomid);
                        printf("Accommodation Allocated Successfully\n");
                    }
                    else
                    {
                        printf("Gender constraint failed\n");
                        status = FAIL;
                    }
                }
            }
        }
    }
    if(found == 0)
    {
        printf("Room not found\n");
        status = FAIL;
    }
    return status;
}
int Enroll_Session(struct participant p[],int n,struct session s[],int sn,char email[],char sname[])
{
    int status = SUCCESS;
    int i=findparticipant(p,n,email);
    int j=findsession(s,sn,sname);
    if(i==-1)
    {
        printf("Participant not found\n");
        status=FAIL;
    }
    else if(j==-1)
    {
        printf("Session not found\n");
        status = FAIL;
    }
    else if(count_sessions(p[i])>=maxenrol)
    {
        printf("Max sessions reached\n");
        status = FAIL;
    }
    int flag = 0;
    for(int k=0;k<maxsessioncap && flag == 0;k++)
    {
        if(s[j].emails[k][0]=='\0')
        {
            strcpy(s[j].emails[k],email);
            flag = 1;
        }
    }
    flag = 0;
    for(int k=0;k<maxenrol && flag == 0;k++)
    {
        if(p[i].sessions[k][0]=='\0')
        {
            strcpy(p[i].sessions[k],sname);
            flag = 1;
        }
    }
    printf("Session Enrolled Successfully\n");
    return status;
}
int Participant_Check_In(struct participant p[],int n,char email[])
{
    int status = SUCCESS;
    int i=findparticipant(p,n,email);
    if(i==-1)
    {
        printf("Participant not found\n");
        status = FAIL;
    }
    else if(p[i].payment_status==PENDING)
    {
        printf("Payment not completed\n");
        status = FAIL;
    }
    else
    {
        p[i].checkin=YES;
        printf("Check-In Successful\n");
    }
    return status;
}
void Display_Top_Participants(struct participant p[], int n, struct payment_log pay[], int pc)
{
    int idx[max_participants];
    int k = 0;
    for(int i = 0; i < n; i++)
    {
        if(p[i].active == YES && p[i].payment_status == PAID)
        {
            idx[k++] = i;
        }
    }
    for(int i = 0; i < k - 1; i++)
    {
        int best = i;
        for(int j = i + 1; j < k; j++)
        {
            int a = idx[best];
            int b = idx[j];
            int order_a = pc, order_b = pc;
            int flag = 0;
            for(int x = 0; x < pc && flag == 0; x++)
            {
                if(strcmp(pay[x].email, p[a].email) == 0)
                {
                    order_a = x;
                    flag = 1;
                }
            }
            flag = 0;
            for(int x = 0; x < pc && flag == 0; x++)
            {
                if(strcmp(pay[x].email, p[b].email) == 0)
                {
                    order_b = x;
                    flag = 1;
                }
            }
            int better = 0;
            if(order_b < order_a)
            {
                better = 1;
            }
            else if(order_a == order_b)
            {
                int sa = count_sessions(p[a]);
                int sb = count_sessions(p[b]);
                if(sb > sa)
                {
                    better = 1;
                }
                else if(sa == sb)
                {
                    if(strcmp(p[b].name, p[a].name) < 0)
                    {
                        better = 1;
                    }
                }
            }
            if(better)
            {
                best = j;
            }
        }
        int temp = idx[i];
        idx[i] = idx[best];
        idx[best] = temp;
    }
    printf("Top Participants:\n");
    int limit;
    if(k < 5)
    {
        limit = k;
    }
    else
    {
        limit = 5;
    }
    for(int i = 0; i < limit; i++)
    {
        printf("%s %s\n", p[idx[i]].name, p[idx[i]].email);
    }
}
void Generate_Food_Report(struct participant p[],int n)
{
    int veg=0,nonveg=0,jain=0,custom=0;
    for(int i=0;i<n;i++)
    {
        if(p[i].active==YES)
        {
            if(strcmp(p[i].food,"veg")==0)
            {
                veg++;
            }
            else if(strcmp(p[i].food,"nonveg")==0)
            {
                nonveg++;
            }
            else if(strcmp(p[i].food,"jain")==0)
            {
                jain++;
            }
            else
            {
                custom++;
            }
        }
    }
    printf("Veg:%d NonVeg:%d Jain:%d Custom:%d\n",veg,nonveg,jain,custom);
}
void Generate_Room_Occupancy(struct room r[],int n)
{
    for(int i=0;i<n;i++)
    {
        if(r[i].capacity>0)
        {
            float occ=(float)r[i].occupied/r[i].capacity*100;
            printf("%s %.2f%%\n",r[i].roomID,occ);
        }
    }
}
int Update_or_Delete_Participant(struct participant p[],int n,struct room r[],int roomCount,struct session s[],int sessionCount,char email[])
{
    int status = SUCCESS;
    int participantIndex = findparticipant(p, n, email);
    int choice;
    int roomIndex = 0;
    int emailIndex = 0;
    int shiftIndex = 0;
    int sessionIndex = 0;
    int foundRoom = 0;
    int tempIndex = 0;
    if(participantIndex == -1)
    {
        printf("Participant not found\n");
        status = FAIL;
    }
    else
    {
        printf("1.Update 2.Delete: ");
        scanf("%d",&choice);

        if(choice == 1)
        {
            printf("Enter New Name: ");
            scanf("%s", p[participantIndex].name);
            printf("Updated Successfully\n");
        }
        else
        {
            roomIndex = 0;
            while(roomIndex < roomCount)
            {
                if(strcmp(r[roomIndex].roomID, p[participantIndex].room) == 0)
                {
                    emailIndex = 0;
                    while(emailIndex < r[roomIndex].occupied)
                    {
                        if(strcmp(r[roomIndex].emails[emailIndex], email) == 0)
                        {
                            shiftIndex = emailIndex;
                            while(shiftIndex < r[roomIndex].occupied - 1)
                            {
                                strcpy(r[roomIndex].emails[shiftIndex], r[roomIndex].emails[shiftIndex + 1]);
                                shiftIndex++;
                            }
                            r[roomIndex].occupied--;
                            emailIndex = r[roomIndex].occupied;
                        }
                        emailIndex++;
                    }
                    roomIndex = roomCount;
                }
                roomIndex++;
            }
            sessionIndex = 0;
            while(sessionIndex < sessionCount)
            {
                emailIndex = 0;
                while(emailIndex < maxsessioncap)
                {
                    if(strcmp(s[sessionIndex].emails[emailIndex], email) == 0)
                    {
                        shiftIndex = emailIndex;
                        while(shiftIndex < maxsessioncap - 1)
                        {
                            strcpy(s[sessionIndex].emails[shiftIndex], s[sessionIndex].emails[shiftIndex + 1]);
                            shiftIndex++;
                        }
                        s[sessionIndex].emails[maxsessioncap - 1][0] = '\0';
                    }
                    emailIndex++;
                }
                sessionIndex++;
            }
            p[participantIndex].active = NO;
            p[participantIndex].checkin = NO;
            p[participantIndex].payment_status = PENDING;
            p[participantIndex].room[0] = '\0';
            p[participantIndex].amount = 0;
            p[participantIndex].trans[0] = '\0';
            tempIndex = 0;
            while(tempIndex < maxenrol)
            {
                p[participantIndex].sessions[tempIndex][0] = '\0';
                tempIndex++;
            }
            printf("Deleted Successfully\n");
        }
    }
    return status;
}
int Delete_Session(struct session s[], int n,struct participant p[], int participant_count,char session_name[])
{
    int status = SUCCESS;
    int index = findsession(s, n, session_name);
    if(index == -1)
    {
        printf("Session not found\n");
        status = FAIL;
    }
    else
    {
        int i = 0;
        int j = 0;
        while(i < participant_count)
        {
            j = 0;
            while(j < maxenrol)
            {
                if(strcmp(p[i].sessions[j], session_name) == 0)
                {
                    p[i].sessions[j][0] = '\0';
                }
                j++;
            }
            i++;
        }
        i = 0;
        while(i < maxsessioncap)
        {
            s[index].emails[i][0] = '\0';
            i++;
        }
        s[index].name[0] = '\0';
        printf("Session Deleted\n");
    }
    return status;
}
int Merge_Sessions(struct session s[],int n,char s1[],char s2[])
{
    int status = SUCCESS;
    int i=findsession(s,n,s1);
    int j=findsession(s,n,s2);
    int flag = 0;
    if(i==-1 || j==-1)
    {
        printf("Session not found\n");
        status = FAIL;
    }
    else
    {
        for(int k=0;k<maxsessioncap;k++)
        {
            flag = 0;
            if(s[j].emails[k][0]!='\0')
            {
                for(int m=0;m<maxsessioncap && flag == 0;m++)
                {
                    if(s[i].emails[m][0]=='\0')
                    {
                        strcpy(s[i].emails[m],s[j].emails[k]);
                        flag = 1;
                    }
                }   
            }
        }
        s[j].name[0]='\0';
        printf("Sessions Merged\n");
    }
    return status;
}
void Display_Participant_Table(struct participant p[],int n)
{
    int ch;
    printf("1.Name Email Food Room\n");
    printf("2.Name Payment Sessions\n");
    scanf("%d",&ch);
    for(int i=0;i<n;i++)
    {
        if(p[i].active==YES)
        {
            if(ch==1)
            {
                printf("%s %s %s %s\n",p[i].name,p[i].email,p[i].food,p[i].room);
            }
            else
            {
                printf("%s %d\n",p[i].name,p[i].payment_status);
            }
        }
    }
}
int main()
{
    struct participant p[max_participants];
    struct room r[max_rooms];
    struct session s[max_sessions];
    struct payment_log pay[max_payments];
    initialise_participants(p,max_participants);
    initialise_rooms(r,max_rooms);
    initialise_sessions(s,max_sessions);
    initialise_payments(pay,max_payments);
    int count=0;
    int paycount=0;
    int ch;
    int exit = 0;
    while(exit == 0)
    {
        printf("   PARTICIPANT MANAGEMENT SYSTEM         \n");
        printf(" \n");
        printf("1. Register_Participant\n");
        printf("2. Update Payment(email)\n");
        printf("3. Allocate Accommodation(email)\n");
        printf("4. Enroll Session(email, session name)\n");
        printf("5. Participant_Check_In(email)\n");
        printf("6. Display_Top_Participants\n");
        printf("7. Generate_Food_Report\n");
        printf("8. Generate_Room Occupancy\n");
        printf("9. Update_or_Delete_Participant(email)\n");
        printf("10. Delete_Session(session_name)\n");
        printf("11. Merge Sessions(session1, session2)\n");
        printf("12. Display_Participant_Table\n");
        printf("13. Exit\n");
        printf(" \n");
        printf("Enter your choice: ");
        scanf("%d",&ch);
        if(ch==1)
        {
            Register_Participant(p,&count);
        }
        else if(ch==2)
        {
            char email[emaillen];
            printf("Enter Email: ");
            scanf("%s",email);
            Update_Payment(p,count,pay,&paycount,email);
        }
        else if(ch==3)
        {
            char email[emaillen];
            printf("Enter Email: ");
            scanf("%s",email);
            Allocate_Accommodation(p,count,r,max_rooms,email);
        }
        else if(ch==4)
        {
            char email[emaillen],sname[sessionlen];
            printf("Enter Email: ");
            scanf("%s",email);
            printf("Enter Session Name: ");
            scanf("%s",sname);
            Enroll_Session(p,count,s,max_sessions,email,sname);
        }
        else if(ch==5)
        {
            char email[emaillen];
            printf("Enter Email: ");
            scanf("%s",email);
            Participant_Check_In(p,count,email);
        }
        else if(ch==6)
        {
            Display_Top_Participants(p, count, pay, paycount);
        }
        else if(ch==7)
        {
            Generate_Food_Report(p,count);
        }
        else if(ch==8)
        {
            Generate_Room_Occupancy(r,max_rooms);
        }
        else if(ch==9)
        {
            char email[emaillen];
            printf("Enter Email: ");
            scanf("%s",email);
            Update_or_Delete_Participant(p, count, r, max_rooms, s, max_sessions, email);
        }
        else if(ch==10)
        {
            char name[sessionlen];
            printf("Enter Session Name: ");
            scanf("%s",name);
            Delete_Session(s, max_sessions, p,count,name);
        }
        else if(ch==11)
        {
            char s1[sessionlen],s2[sessionlen];
            printf("Enter Session1: ");
            scanf("%s",s1);
            printf("Enter Session2: ");
            scanf("%s",s2);
            Merge_Sessions(s,max_sessions,s1,s2);
        }
        else if(ch==12)
        {
            Display_Participant_Table(p,count);
        }
        else if(ch==13)
        {
            exit =1;
            printf("closing session\n");
        }
        else
        {
            printf("Invalid Choice\n");
        }
    }
    return 0;
}