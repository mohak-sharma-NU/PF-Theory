#include <stdio.h>
#include <string.h>
void reverseWords(char sentence[]) {
    char reversed[100] = ""; // Array to hold the reversed sentence
    char word[20];
    int length = strlen(sentence)-1;
    int wordcount = 0;
    int i=0;
    while (length>=0)
    {
        while(sentence[length]==' ' && length>=0)
        {
            length--;
        }
        i = length; // WordEnd postion = length
        // Missing code: Loop through the sentence to extract words and store them in reversed order
        while(sentence[i]!= ' ' && i>=0)
        {
            i--;
        }
        //StartofWord at position = i - 1
        // copying it backwards
        strncpy(word, &sentence[i + 1], length-i);
        word[length-i] = '\0';
        length = i;
        puts(word);
        strcat(reversed, word);
        strcat(reversed, " ");
    }
    reversed[strlen(reversed) -1] = '\0';
    strcpy(sentence, reversed);
}

void swap(int *a,int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}
int main() {

    int a,b;
    printf("Enter a: ");
    scanf("%d",&a);
    printf("Enter b: ");
    scanf("%d",&b);
    swap(&a,&b);

    printf("After swap: a = %d,b = %d",a,b);
    // char sentence[100];
    // printf("Enter a sentence: ");
    // fgets(sentence, sizeof(sentence)-1, stdin);
    // sentence[strcspn(sentence, "\n")] = '\0';
    // reverseWords(sentence);
    // printf("Reversed sentence: %s\n", sentence);
    // printf("strlen(sentence) = %d", strlen(sentence) );
    return 0;
}