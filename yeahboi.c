#include <stdio.h>
#define MAX 1000

/* Find length of the array */
int len(char s[])
{
    int i = 0;
    while (s[i] != '\0')
        i++;
    return i;
}

/* Create LPS array */
void lpsArray(char pat[], int m, int lps[])
{
    int i = 1, j = 0;
    lps[0] = 0;

    while (i < m)
    {
        if (pat[i] == pat[j])
        {
            j++;
            lps[i] = j;
            i = i + 1;
        }
        else if (j != 0)
        {
            j = lps[j - 1];
        }
        else
        {
            lps[i] = 0;
            i = i + 1;
        }
    }
}

/* KMP search and replace */
int replace(char str[], char pat[], char rep[], char res[])
{
    int n = len(str), m = len(pat), r = len(rep);
    int lps[MAX], i = 0, j = 0, k = 0, count = 0;

    lpsArray(pat, m, lps);

    while (i < n)
    {
        if (str[i] == pat[j])
        {
            i++;
            j++;

            if (j == m)
            {
                /* Copy replacement string */
                for (int x = 0; x < r; x++)
                {
                    res[k] = rep[x];
                    k = k + 1;
                }

                count++;
                j = 0;
            }
        }
        else if (j != 0)
        {
            j = lps[j - 1];
        }
        else
        {
            res[k++] = str[i++];
       
        }
    }

    res[k] = '\0';
    return count;
}

int main()
{
    char STR[MAX], PAT[MAX], REP[MAX], RES[MAX];
    int count;

    printf("Enter Main String: ");
    scanf("%[^\n]%*c", STR);

    printf("Enter Pattern String: ");
    scanf("%[^\n]%*c", PAT);

    printf("Enter Replace String: ");
    scanf("%[^\n]%*c", REP);

    count = replace(STR, PAT, REP, RES);

    if (count > 0)
        printf("\nResultant String: %s\nOccurrences: %d", RES, count);
    else
        printf("\nPattern NOT found in the main string.");

    return 0;
}