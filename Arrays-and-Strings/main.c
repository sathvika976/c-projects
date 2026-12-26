
#include <stdio.h>

#define MAX 200

// Function to calculate string length manually
int stringLength(char str[])
{
    int length = 0;

    while (str[length] != '\0')
    {
        length++;
    }

    return length;
}

// Function to count words
int countWords(char str[])
{
    int count = 0;
    int inWord = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] != ' ' && str[i] != '\n' &&
            str[i] != '\t')
        {
            if (inWord == 0)
            {
                count++;
                inWord = 1;
            }
        }
        else
        {
            inWord = 0;
        }
    }

    return count;
}

// Function to reverse the sentence
void reverseString(char str[])
{
    int length = stringLength(str);

    printf("Reversed sentence: ");

    for (int i = length - 1; i >= 0; i--)
    {
        printf("%c", str[i]);
    }

    printf("\n");
}

int main()
{
    char sentence[MAX];

    printf("Enter a sentence: ");

    if (fgets(sentence, MAX, stdin) == NULL)
    {
        printf("Input error!\n");
        return 1;
    }

    int length = stringLength(sentence);

    // Remove newline from length if present
    if (length > 0 && sentence[length - 1] == '\n')
    {
        sentence[length - 1] = '\0';
        length--;
    }

    printf("\nSentence length: %d\n", length);

    printf("Word count: %d\n", countWords(sentence));

    reverseString(sentence);

    return 0;
}
