#include "avlset.h"
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <inttypes.h>

struct node
{
    int32_t key;
    int height;
    size_t size;
    struct node *left;
    struct node *right;
};

struct AvlSet {
    struct node *root;
};


static void update_node(struct node *node)
{
    int left_height = 0;
    int right_height = 0;
    size_t left_size = 0;
    size_t right_size = 0;

    if(node->left != NULL)
    {
        left_height = node->left->height;
        left_size = node->left->size;
    }

    if(node->right != NULL)
    {
        right_height = node->right->height;
        right_size = node->right->size;
    }

    if(left_height > right_height)
        node->height = left_height + 1;
    else
        node->height = right_height + 1;

    node->size = left_size + right_size + 1;
}

static struct node *rotate_right(struct node *root)
{
    struct node *new_root = root->left;
    root->left = new_root->right;
    new_root->right = root;
    
    update_node(root);
    update_node(new_root);

    return new_root;
}

static struct node *rotate_left(struct node *root)
{
    struct node *new_root = root->right;
    root->right = new_root->left;
    new_root->left = root;

    update_node(root);
    update_node(new_root);

    return new_root;
}

static struct node *rebalance(struct node *root)
{
    if(root == NULL)
        return root;

    int left_h = 0;
    int right_h = 0;

    if(root->left != NULL)
        left_h = root->left->height;

    if(root->right != NULL)
        right_h = root->right->height;

    update_node(root);

    if(left_h - right_h > 1)
    {
        int left_left_height = 0;
        int left_right_height = 0;

        if(root->left->left != NULL)
            left_left_height = root->left->left->height;
        if(root->left->right != NULL)
            left_right_height = root->left->right->height;

        if(left_right_height > left_left_height)
            root->left = rotate_left(root->left);
            
        return rotate_right(root);
    }

    if(right_h - left_h > 1)
    {
        int right_left_height = 0;
        int right_right_height = 0;

        if(root->right->right != NULL)
            right_right_height = root->right->right->height;
        if(root->right->left != NULL)
            right_left_height = root->right->left->height;

        if(right_left_height > right_right_height)
            root->right = rotate_right(root->right);
            
        return rotate_left(root);
    }

    return root;
}

static void destroy(struct node *root)
{
    if(root == NULL)
        return;

    destroy(root->left);
    destroy(root->right);

    free(root);
}

static struct node *insert(struct node *root, int32_t key, int *ok)
{
    if(root == NULL)
    {
        struct node *new_node = malloc(sizeof(struct node));
        if(new_node == NULL)
        {
            *ok = 0;
            return NULL;
        }
        new_node->key = key;
        new_node->height = 1;
        new_node->size = 1;

        new_node->left = NULL;
        new_node->right = NULL;
    
        return new_node;
    }

    if(key < root->key)
        root->left = insert(root->left, key, ok);
    else if(key > root->key)
        root->right = insert(root->right, key, ok);
    else
        return root;

    return rebalance(root);
}

static struct node *delete(struct node *root, int32_t key)
{
    if(root == NULL)
        return NULL;
    if(key < root->key)
        root->left = delete(root->left, key);
    else if(key > root->key)
        root->right = delete(root->right, key);
    else
    {
        if(root->left == NULL || root->right == NULL)
        {
            struct node *child = NULL;

            if(root->left != NULL)
                child = root->left; 
            else    
                child = root->right;

            free(root);
            return child;
        }

        struct node *min_node_right = root->right;
        while(min_node_right->left != NULL)
        {
            min_node_right = min_node_right->left;
        }

        root->key = min_node_right->key;
        root->right = delete(root->right, root->key);
    }
    return rebalance(root);
}

static struct node const *find(struct node const *root, int32_t key)
{
    while(root != NULL)
    {
        if(root->key == key)
            return root;
        else if(root->key < key)
            root = root->right;
        else
            root = root->left;
    }
    return NULL;
}

static struct node const *next(struct node const *root, int32_t key)
{
    struct node const *answ_next = NULL;
    while(root != NULL)
    {
        if(root->key > key)
        {
            answ_next = root;
            root = root->left;
        }
        else
            root = root->right;
    }
    return answ_next;
}

static struct node const *prev(struct node const *root, int32_t key)
{
    struct node const *answ_prev = NULL;
    while(root != NULL)
    {
        if(root->key < key)
        {
            answ_prev = root;
            root = root->right;
        }
        else
            root = root->left;
    }
    return answ_prev;
}

static struct node const *kth(struct node const *root, size_t k)
{
    while(root != NULL)
    {
        size_t left_size = 0;
        if(root->left != NULL)
            left_size = root->left->size;
        if(k < left_size)
            root = root->left;
        else if(k == left_size)
            return root;
        else
        {
            k = k - (left_size + 1);
            root = root->right;
        }
    }
    return NULL;
}

static size_t rank(struct node const *root, int32_t key)
{
    size_t result = 0;
    while(root != NULL)
    {
        if(key <= root->key)
            root = root->left;
        else
        {
            if(root->left != NULL)
                result = result + root->left->size + 1;
            else
                result = result + 1;

            root = root->right;
        }
    }
    return result;
}


static size_t count_less_or_eq(const struct node *root, int32_t key)
{
    size_t count = 0;
    while(root != NULL)
    {
        if(root->key <= key)
        {
            count++;
            if(root->left != NULL)
                count = count + root->left->size;
            
            root = root->right;
        }
        else
            root = root->left;
    }

    return count;
}

static size_t range_count(struct node const *root, int32_t left, int32_t right)
{
    if(left > right)
        return 0;

    size_t a = count_less_or_eq(root, right);
    size_t b = rank(root, left);
    return a-b;
}

AvlSet *avlset_create(void)
{
    AvlSet *set = malloc(sizeof(*set));
    if (set != NULL)
        set->root = NULL;
    return set;
}

void avlset_clear(AvlSet *set)
{
    if (set == NULL)
        return;
    destroy(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set)
{
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key)
{
    int ok = 1;
    set->root = insert(set->root, key, &ok);
    if (!ok)
    {
        avlset_destroy(set);
        exit(EXIT_FAILURE);
    }
}

void avlset_delete(AvlSet *set, int32_t key)
{
    set->root = delete(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key)
{
    const struct node *found = find(set->root, key);
    if(found != NULL)
        return true;
    else
        return false;    
}

static bool get_key(const struct node *node, int32_t *result)
{
    if (node == NULL)
        return false;
    *result = node->key;
    return true;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result)
{
    return get_key(next(set->root, key), result);
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result)
{
    return get_key(prev(set->root, key), result);
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result)
{
    return get_key(kth(set->root, k), result);
}

uint32_t avlset_rank(const AvlSet *set, int32_t key)
{
    return (uint32_t)rank(set->root, key);
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right)
{
    return (uint32_t)range_count(set->root, left, right);
}


