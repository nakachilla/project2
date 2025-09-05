#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
#include <iostream>
#include <cstdlib>
using namespace std;
int currentMem=0;
int maxMem=0;
class LongInt
{
public:
    int r;
    int *n;
    bool sign;
    LongInt(int s)
    {
        r=s;
        n=new int[s];
        sign=false;
    };
    LongInt()
    {
      n= NULL;
      r=0;
      sign=false;
    };
    LongInt(const LongInt &other)
    {
        r=other.r;
        n=new int[other.r];
        sign=other.sign;
        for (int i=0;i<r;i++)
        {
            n[i]=other.n[i];
        }
    };
    ~LongInt()
    {
        delete[]n;
    };
    LongInt& operator=(const LongInt& other)
    {
       if (this != &other)
        {
          delete[] n;
          n=new int[other.r];
          r=other.r;
          sign=other.sign;
          for (int i=0;i<r;i++)
          {
              n[i]=other.n[i];
          }
        }
     return *this;
    };
char Compare(LongInt a, LongInt b)
 {
     if ((a.r)>(b.r)) return ('>');
     if ((b.r)>(a.r)) return ('<');
     if ((a.r)==(b.r))
     {
         for (int i=0;i<(a.r)-1;i++)
         {
             if ((a.n[i])>(b.n[i])) return ('>');
             if ((b.n[i])>(a.n[i])) return ('<');
         }
     }
 };
 LongInt operator-(const LongInt& other) const
 {

    int p=0; int y=0; int d=0;
    if (r>other.r)
    {
        d=(r)-1;
        p=(other.r)-1;
        y=r-other.r;
    }
    if (r==other.r) d=r-1;
    LongInt result(d+1);
    for (int i=0;i<d+2;i++)
    {
     result.n[i]=0;
    }
    for (int i=d;i>=0;i--)
    {
     if (r>other.r)
     {
     if (i>=y)
     {
         if (n[i]>=other.n[p])
            result.n[i]=(n[i]-other.n[p]);
        if (n[i]<other.n[p])
        {
            n[i]+=10;
            if ((i-1)!=0)
                (n[i-1])--;
            result.n[i]=(n[i]-other.n[p]);
        }
     }
     if (i<y) result.n[i]=(n[i]);
     p--;
     }
     if (r==other.r)
     {
         if (n[i]>=other.n[i])
            result.n[i]=(n[i]-other.n[i]);
        if (n[i]<other.n[i])
        {
            n[i]+=10;
            if ((i-1)!=0)
                (n[i-1])--;
            result.n[i]=(n[i]-other.n[i]);
        }
     }
    }
    return result;
 };
LongInt operator+(const LongInt& other)
{
    char q;
    q=Compare(*this,other);
    if ((q=='>')&&(!(this->sign)))
    {
        LongInt result;
        result=*this-other;
        result.sign=true;
        printf("hello case1");
        return result;
    }
    if ((q=='>')&&(!(other.sign)))
    {
        LongInt result((*this)-other);
        return result;

    }
    if((q=='<')&&(!(other.sign)))
    {
        LongInt result(other-*this);
        result.sign=true;
        return result;
    }
    if((q=='<')&&(!(this->sign)))
    {
        LongInt result(other-*this);
        return result;
    }
      int d=0;
      int i=0; int j=0;
      int y=0; int p=0;
      if (r>other.r)
       {
            d=(r)-1;
            p=(other.r)-1;
            y=(r-other.r);
       }
      if (other.r>r)
       {
            d=(other.r)-1;
            p=(r)-1;
            y=(other.r-r);
       }
      if (r==other.r) d=(r)-1;
      LongInt result(d+2);
      int rm=d+1;
      for (int i=0;i<d+2;i++)
       {
       result.n[i]=0;
       }
      for (i=d;i>=0;i--)
      {
       int k=0;
       if (r>other.r)
        {
         if (i>=y)
          {
            k=((n[i])+(other.n[p]));
          }
 if (i<y) k=(n[i]);
     }
 if (other.r>r)
     {
 if (i>=y) k=((n[p])+(other.n[i]));
 if (i<y) k=(other.n[i]);
     }
 if (r==other.r) k=(n[i]+other.n[i]);
 if (k>=10)
     {
 result.n[rm]=k%10;
 if (i!=0) n[i-1]+=1;
 if (i==0) result.n[rm-1]+=1;
      }
 if (k<10) result.n[rm]=k;
 p--;
 rm--;
 }
 return result;
};
 LongInt StrToLongInt(char s[])
 {
     int l=strlen(s);
     LongInt result(l);
     if (s[0]!='-')
     {
        for (int i=0; s[i]!='\0';i++)
            {
                int m=s[i]-'0';
                result.n[i]=m;
            }
     }
     if (s[0]=='-')
     {
         result.sign=true;
         for (int i=1; s[i]!='\0';i++)
            {
                int m=s[i]-'0';
                result.n[i]=m;
            }
     }
     return result;
 };
 LongInt operator*(const LongInt& other)
 {
    int len1=r;
    int len2=other.r;
    int resLen=len1+len2;
    int *res=(int*)malloc(resLen*sizeof(res[0]));
    for (int i = 0; i < resLen; i++) {
        res[i] = 0;
    }
    for (int i=0; i<len1; i++) {
        for (int j=0; j<len2; j++) {
            int digit1=n[len1-1-i];
            int digit2=other.n[len2-1-j];
            res[i+j]+=digit1*digit2;
        }
    }
    for (int i=0; i<resLen; i++) {
            res[i+1]=res[i+1]+(res[i]/10);
            res[i]=(res[i]%10);
    }
    int i;
    char result[400];
    for (i=resLen-1; ((i>0)&&(res[i]==0)); i--);
    for (int j=i, k=0; j>= 0; j--, k++) {
        result[k] = res[j]+'0';
    }
    result[i+1]='\0';
    int l=strlen(result);
    LongInt t(StrToLongInt(result));
    if ((other.sign)&&!(this->sign))
    if (!(other.sign)&&(this->sign)) {t.sign=true; printf("case+*-");}t.sign=true;
    if ((other.sign)&&(this->sign)) t.sign=false;
    if (!(other.sign)&&!(this->sign)) t.sign=false;
    return t;

};
};
LongInt StrToLongInt(char s[])
 {
     int l;
     if (s[0]=='-') l=strlen(s)-1;
     if (s[0]!='-') l=strlen(s);
     LongInt result(l);
     if (s[0]!='-')
     {
        for (int i=0; s[i]!='\0';i++)
            {
                int m=s[i]-'0';
                result.n[i]=m;
            }
     }
     if (s[0]=='-')
     {
         result.sign=true;
         for (int i=1, j=0; (s[i]!='\0')&&(j<result.r);i++,j++)
     {
         int m=s[i]-'0';
         result.n[j]=m;
     }
     }
     return result;
 }
  char Compare(LongInt a, LongInt b)
 {
     if ((a.r)>(b.r)) return ('>');
     if ((b.r)>(a.r)) return ('<');
     if ((a.r)==(b.r))
     {
         for (int i=0;i<(a.r)-1;i++)
         {
             if ((a.n[i])>(b.n[i])) return ('>');
             if ((b.n[i])>(a.n[i])) return ('<');
         }
     }
 }
LongInt* PolinomRand(int setdeg, int razkf)
{
    LongInt* b=(LongInt*)malloc(setdeg*sizeof(LongInt));
    for (int i=0;i<setdeg;i++)
    {
        b[i].r=razkf;
        b[i].n=(int*)malloc(razkf*sizeof(b[i].n[0]));
    }
    for (int i=0;i<setdeg;i++)
    {
        for (int j=0;j<razkf;j++)
        {
            if (j==0) b[i].n[j]=(1+rand()%9);
            if (j>0) b[i].n[j]=(rand()%9);
        }
    }
    printf("—генерированный многочлен: f(x)=");
    for (int i=0;i<setdeg;i++)
    {
        for (int j=0; j<razkf; j++)
        {
            if (j<razkf-1) printf("%d",(b[i].n[j]));
            if ((i!=setdeg-1)&&(j==razkf-1))printf("%dx^%d +",(b[i].n[j]),setdeg-1-i);

            if ((i==setdeg-1)&&(j==razkf-1)) printf("%d\n",(b[i].n[j]));
        }
    }

    return b;
}
LongInt Gorner(LongInt *b, int deg, LongInt a, int* razmer)
{
    LongInt result(b[0]);
    for (int i=1;i<deg;i++)
    {
        result=a*result+b[i];
        for (int j=0;j<result.r;j++)
        {
            //printf("%d",result.n[j]);
        }
        printf("\n");
    }
    *razmer=result.r;
    return result;
}

int main()
{
    setlocale(LC_ALL, "Rus");
    printf("¬ведите степень многочлена:");
    int deg; int razr;
    scanf("%d",&deg);
    fflush(stdin);
    deg++;
    printf("¬ведите количество разр€дов чисел-коэффициентов:");
    scanf("%d",&razr);
    fflush(stdin);
    LongInt* c=(LongInt*)malloc(deg*sizeof(LongInt));
    for (int i=0;i<deg;i++)
    {
        c[i].r=razr;
        c[i].n=(int*)malloc(razr*sizeof(c[i].n[0]));
    }
    c=PolinomRand(deg,razr);
    char sd[100];
    printf("¬ведите число x, дл€ вычислени€ f(x):");
    scanf("%s",&sd);
    fflush(stdin);
    LongInt a1(StrToLongInt(sd));
    int gg; Gorner(c,deg,a1,&gg);
    LongInt fx(gg);
    fx=Gorner(c,deg,a1,&gg);
    free(c);
    printf("f(%s)=",sd);
    if (fx.n[0]==0)
        for (int i=1;i<fx.r;i++)
    {
        printf("%d",fx.n[i]);
    }
    if (fx.n[0]!=0)
    for (int i=0;i<fx.r;i++)
    {
        printf("%d",fx.n[i]);
    }
    //printf("\n%d",currentMem);
    return 0;
}
