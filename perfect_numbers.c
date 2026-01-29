#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>
#include<string.h>
#include<time.h>
int size,temp,count;
FILE *fp;
int *arr;
int perfect_number(int n);
void *function(void *ptr);
int main()
{
    fp = fopen("OutMain.log","a");
    count = 0;
    int n,k,i,j,p=1;
    FILE *fp3 = fopen("input.txt","r");
    fscanf(fp3,"%d%d",&n,&k);
    pthread_t tid[k];
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    size = n/k + 1;
    arr = malloc(sizeof(int)*size);
    int *ptr = malloc(sizeof(int)*size);
    for(i=1;i<k;i++)
    {
        for(j=0;j<size;j++) 
        {
            ptr[j] = p;
            p++;
        }
        pthread_create(&tid[i-1],&attr,function,(void *)ptr);
        pthread_join(tid[i-1],NULL);
        if(temp!=0)
        {
            fprintf(fp,"Thread %d : ",i);
            for(j=0;j<temp;j++) fprintf(fp,"%d ",arr[j]);
            fprintf(fp,"\n");
            temp = 0;
        }
    }
    size = n - p + 1;
    int *p1 = malloc(sizeof(int)*size);
    for(j=0;j<size;j++) 
    {
        p1[j] = p;
        p++;
    }
    pthread_create(&tid[k-1],&attr,function,(void *)p1);
    pthread_join(tid[k-1],NULL);
    free(arr);
    free(ptr);
    free(p1);
    return 0;
}
int perfect_number(int n)
{
    int i,res=0;
    for(i=1;i<n;i++) if(n%i==0) res = res + i;
    if(res == n) return 1;
    else return 0;
}
void *function(void *ptr)
{
    int i,res=0,n,p=0;
    int *p1 = (int *) ptr;
    char str[20],s[10];
    strcpy(str,"OutFile");
    sprintf(s,"%d",count);
    strcat(str,s);
    strcpy(s,".log");
    strcat(str,s);
    FILE *fp1;
    fp1 = fopen(str,"w");
    for(i=0;i<size;i++) 
    {
        if(perfect_number(p1[i])==1) 
        {
            fprintf(fp1,"%d:Is perfect Number\n",p1[i]);
            arr[p] = p1[i];
            p++;
        }
        else fprintf(fp1,"%d: Not a perfect Number\n",p1[i]);
    }
    temp = p;
    count++;
    pthread_exit(0);
}