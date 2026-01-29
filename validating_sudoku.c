#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<omp.h>
#include <time.h>
int N,K;
int *a,*v,*w;
struct data
{
    int row1,row2,col1,col2,grid1,grid2,id;
};
typedef struct data Data;
int check_row(int x)
{
    int i,b[N];
    for(i=0;i<N;i++) b[i] = 0;
    for(i=0;i<N;i++) b[a[x*N+i]%N] = 1;
    for(i=0;i<N;i++) if(b[i]==0) return 0;
    return 1;
}
int check_col(int x)
{
    int i,res=0,b[N];
    for(i=0;i<N;i++) b[i] = 0;
    for(i=0;i<N;i++) b[a[x+i*N] % N] = 1;
    for(i=0;i<N;i++) if(b[i]==0) return 0;
    return 1;
}
int check_grid(int x)
{
    int i,j,res=0,n = sqrt(N),b[N];
    int start = N*n*(x/n) + n*(x%n);
    for(i=0;i<N;i++) b[i] = 0;
    for(j=0;j<n;j++)
    {
        for(i=start;i<start+n;i++) b[a[i+j*N]%N] = 1;
    }
    for(i=0;i<N;i++) if(b[i]==0) return 0;
    return 1;
}
void function(Data *d)
{
    int i,j;
    if(d->row1 != -1)
    {
        for(i=d->row1;i<=d->row2;i++)
        {
            w[i] = d->id;
            v[i] = check_row(i);
        }
    }
    if(d->col1 != -1)
    {
        for(i=d->col1;i<=d->col2;i++)
        {
            w[i+N] = d->id;
            v[i+N] = check_col(i);
        }
    }
    if(d->grid1 != -1)
    {
        for(i=d->grid1;i<=d->grid2;i++)
        {
            w[i+2*N] = d->id;
            v[i+2*N] = check_grid(i); 
        }
    }
}
int main(int argc, char *argv[])
{
    clock_t t;
    t = clock();
    FILE *fp;
    int i,j,res=1,r,c,g,r1,c1,g1,count,temp;
    fp = fopen("input.txt","r");
    fscanf(fp,"%d%d",&K,&N);
    a = (int*)malloc(sizeof(int)*N*N);
    v = (int*)malloc(sizeof(int)*3*N);
    w = (int*)malloc(sizeof(int)*3*N);
    Data d[K];
    count = (3*N)/K;
    r=c=g=N;
    r1=c1=g1=0;
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++) fscanf(fp,"%d",&a[i*N+j]);
    }
    if(count==0) count = 1;
    i = 0;
    while(r!=0 && r1!=N)
    {
        if(i==K) break;
        temp = count;
        d[i].row1 = r1;
        if(temp <= (r-r1))
        {
            d[i].row2 = r1 + temp - 1;
            r1 = d[i].row2 + 1;
            d[i].col1 = d[i].col2 = -1;
            d[i].grid1 = d[i].grid2 = -1;
            temp = count;
            i++;
        }
        else
        {
            d[i].row2 = N-1;
            r = 0;
            temp = count -(d[i].row2 - d[i].row1 + 1);
        }
    }
    while(c!=0 && c1!=N)
    {
        if(i==K) break;
        d[i].col1 = c1;
        if(temp == count) d[i].row1 = d[i].row2 = -1;
        if(temp <= (c-c1))
        {
            d[i].col2 = c1 + temp -1;
            c1 = d[i].col2 + 1;
            d[i].grid1 = d[i].grid2 = -1;
            temp = count;
            i++;
        }
        else
        {
            d[i].col2 = N-1;
            c = 0;
            temp = count - (d[i].col2 - d[i].col1 + 1);
        }
    }
    while(g!=0 && g1!=N)
    {
        if(i==K) break;
        d[i].grid1 = g1;
        if(temp == count) d[i].row1 = d[i].row2 = d[i].col1 = d[i].col2 = -1;
        if(temp <= (g-g1))
        {
            d[i].grid2 = g1 + temp - 1;
            g1 = d[i].grid2 + 1;
            temp = count;
            i++;
        }
        else
        {
            d[i].grid2 = N-1;
            g = 0;
        }
    }
    count = (3*N) % K;
    if(count <= N) d[K-1].grid2 = N-1;
    else
    {
        d[K-1].col2 = c1+count-N-1;
        d[K-1].grid1 = 0;
        d[K-1].grid2 = N-1;
    }
    if((3*N)/K ==0) K = 3*N;
    for(i=0;i<K;i++) d[i].id = i+1;
    omp_set_num_threads(K);
    #pragma omp parallel
    {
        function(&d[omp_get_thread_num()]);
    }
    for(i=0;i<3*N;i++) if(v[i] == 0) res = 0;
    t = clock() - t;
    double time_taken = ((double)t)/CLOCKS_PER_SEC;
    printf("%f ",time_taken);
    fp = fopen("output.txt","w");
    for(i=0;i<N;i++)
    {
        if(v[i]==1) fprintf(fp,"Thread %d checks row %d and is valid\n",w[i],i+1);
        else fprintf(fp,"Thread %d checks row %d and is invalid\n",w[i],i+1);
    }
    for(i=0;i<N;i++)
    {
        if(v[i+N]==1) fprintf(fp,"Thread %d checks column %d and is valid\n",w[i+N],i+1);
        else fprintf(fp,"Thread %d checks column %d and is invalid\n",w[i+N],i+1);
    }
    for(i=0;i<N;i++)
    {
        if(v[i+2*N]==1) fprintf(fp,"Thread %d checks grid %d and is valid\n",w[i+2*N],i+1);
        else fprintf(fp,"Thread %d checks grid %d and is invalid\n",w[i+2*N],i+1);
    }
    if(res == 1) fprintf(fp,"Sudoku is valid\n");
    else fprintf(fp,"Sudoku is invalid\n");
    fprintf(fp,"The total Time taken is %f seconds\n", time_taken);
    fclose(fp);
    // free(a);
    // free(v);
    // free(w);
    return 0;
}