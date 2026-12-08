#include "avlset.h"
#include <stdio.h>
#include <string.h>
#include <inttypes.h>

static void print_result(bool found, int32_t result)
{
    if(found)
        printf("%" PRId32 "\n", result);
    else
        printf("none\n");
}

int main(void)
{
    AvlSet *set = avlset_create();
    if(set == NULL)
        return 1;
    int status = 0;
    char command[12];
    while(scanf("%11s", command) == 1)
    {
        if(strcmp(command, "KTH") == 0)
        {
            uint32_t k;
            if(scanf("%" SCNu32, &k) != 1)
            {
                status = 1;
                break;
            }

            int32_t result = 0;
            bool found = avlset_kth(set, k, &result);
            print_result(found, result);
            continue;
        }

        int32_t key;
        if(scanf("%" SCNd32, &key) != 1)
        {
            status = 1;
            break;
        }
        if(strcmp(command, "INSERT") == 0)
            avlset_insert(set, key);
        else if(strcmp(command, "DELETE") == 0)
            avlset_delete(set, key);
        else if(strcmp(command, "EXISTS") == 0)
        {
            if(avlset_exists(set, key))
                printf("true\n");
            else    
                printf("false\n");
        }
        else if(strcmp(command, "NEXT") == 0)
        {
            int32_t result = 0;
            bool found = avlset_next(set, key, &result);
            print_result(found, result);
        }
        else if(strcmp(command, "PREV") == 0)
        {
            int32_t result = 0;
            bool found = avlset_prev(set, key, &result);
            print_result(found, result);
        }
        else if(strcmp(command, "RANK") == 0)
            printf("%" PRIu32 "\n", avlset_rank(set, key));
        else if(strcmp(command, "RANGE_COUNT") == 0)
        {
            int32_t right;

            if(scanf("%" SCNd32, &right) != 1)
            {
                status = 1;
                break;
            }

            printf("%" PRIu32 "\n", avlset_range_count(set, key, right));
        }
        else
        {
            status = 1;
            break;
        }
    }

    avlset_destroy(set);
    return status;
}
