/* COP 3502C Assignment 5
This program is written by: Colin Hopkins */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct owner
{
    struct owner *left;
    struct owner *right;
    char name[26];
    int fine;
} owner;

owner *create_node(char *name, int fine);
owner *delete(owner *root, char *name);
owner *findNode(owner *current_ptr, char *name);
owner *parent(owner *root, owner *node);
int isLeaf(owner *node);
int hasOnlyLeftChild(owner *node);
int hasOnlyRightChild(owner *node);
owner *maxVal(owner *root);
owner *insert(owner *root, owner *element);
owner *search(owner *current_ptr, char *name, int *depth);
int height(owner *root);
void free_tree(owner *root);
double average(owner *root);
int add(owner *current_ptr);
int num_nodes(owner *root);
int calc_below(owner *root, char *name);

int main(void)
{

    int n; // number of commands to process

    scanf("%d", &n);
    char command[20];
    owner *root = NULL;

    for (int i = 0; i < n; i++)
    {
        scanf("%s", command);

        // Add command
        if (strcmp("add", command) == 0)
        {
            int fine;
            char name[26];
            scanf("%s%d", name, &fine);
            int depth = 0;
            owner *target = search(root, name, &depth); // check if the name is already in the list
            
            if (target == NULL) // couldn't find a match, so we add create a new node and insert it
            {
                owner *new_node = create_node(name, fine);
                root = insert(root, new_node);
                depth = 0;
                owner *target = search(root, name, &depth); // using the search function to get the depth after the node has been inserted
                printf("%s %d %d\n", name, target->fine, depth);
            }

            else // found a match. Update the fine and output the new total
            {
                target->fine += fine;
                printf("%s %d %d\n", name, target->fine, depth);
            }
        }


        // Deduct command
        if (strcmp("deduct", command) == 0)
        {
            char name[26];
            int amount;
            scanf("%s%d", name, &amount);
            int depth = 0;
            owner *target = search(root, name, &depth); 

            // found the name in the tree
            if (target != NULL)
            {
                target->fine -= amount;

                // fine has been paid fully, so remove the node
                if (target->fine <= 0)
                {
                    printf("%s removed\n", name);
                    root = delete(root, name);
                }

                // a balance still remains to be paid, so just output the updated fine
                else
                {
                    printf("%s %d %d\n", name, target->fine, depth);
                }
            }

            // couldn't locate the specified driver
            else
            {
                printf("%s not found\n", name);
            }
        }


        // Search command
        if (strcmp("search", command) == 0)
        {
            char name[26];
            int depth = 0;
            scanf("%s", name);
            owner *target = search(root, name, &depth);

            // found the driver in our tree
            if (target != NULL)
            {
                printf("%s %d %d\n", name, target->fine, depth);
            }

            // couldn't find the driver
            else
            {
                printf("%s not found\n", name);
            }
        }



        // Average command
        if (strcmp("average", command) == 0)
        {
            // compute and print the average fine
            double avg = average(root);
            printf("%.2lf\n", avg);
        }


        // Height balance command
        if (strcmp("height_balance", command) == 0)
        {
            int left_height = height(root->left);
            int right_height = height(root->right);

            printf("left height = %d right height = %d ", left_height, right_height);

            // Check if they're balanced
            if (left_height == right_height)
            {
                printf("balanced\n");
            }

            else
            {
                printf("not balanced\n");
            }
        }


        // Calc below command
        if (strcmp("calc_below", command) == 0)
        {
            char name[26];
            scanf("%s", name);

            // finding the sum of fines of drivers less than or equal to the name lexicographically
            int sum = calc_below(root, name);
            printf("%d\n", sum);
        }
    } // end of command for-loop

    free_tree(root);

} // end of main



// Creates a new node and initializes the contents
// Returns: pointer to the new node
owner *create_node(char *name, int fine)
{
    owner *temp = malloc(sizeof(owner));
    temp->fine = fine;
    strcpy(temp->name, name);
    temp->left = NULL;
    temp->right = NULL;
    return temp;
}


// Deletes a node and rearranges subtree as needed
// Returns: pointer to the root
owner *delete(owner *root, char *name)
{

    owner *delnode, *new_del_node, *save_node;
    owner *par;
    int save_fine;

    delnode = findNode(root, name); // Get a pointer to the node to delete.

    par = parent(root, delnode); // Get the parent of this node.

    // The case where the node to delete is a leaf node.
    if (isLeaf(delnode))
    { 
        // Deleting the only node in the tree.
        if (par == NULL)
        {
            free(root); 
            return NULL;
        }

        // Deletes the node if it's a left child.
        if (strcmp(par->name, name) > 0)
        {
            free(par->left); 
            par->left = NULL;
        }

        // Deletes the node if it's a right child.
        else
        {
            free(par->right); 
            par->right = NULL;
        }

        return root; // Return the root of the new tree.
    }

    // The case where the node to be deleted only has a left child
    if (hasOnlyLeftChild(delnode))
    {

        // Deleting the root node of the tree.
        if (par == NULL)
        {
            save_node = delnode->left;
            free(delnode);    
            return save_node; // Return the new root node of the resulting tree.
        }

        // Deletes the node if it's a left child.
        if (strcmp(par->name, name) > 0)
        {
            save_node = par->left;       // Save the node to delete.
            par->left = par->left->left; // Readjust the parent pointer.
            free(save_node);            
        }

        // Deletes the node if it's a right child.
        else
        {
            save_node = par->right;        // Save the node to delete.
            par->right = par->right->left; // Readjust the parent pointer.
            free(save_node);              
        }

        return root; // Return the root of the tree after the deletion.
    }

    // The case where the deleted node only has a right child.
    if (hasOnlyRightChild(delnode))
    {

        // Node to delete is the root node.
        if (par == NULL)
        {
            save_node = delnode->right;
            free(delnode);
            return save_node;
        }

        // Delete's the node if it is a left child.
        if (strcmp(par->name, name) > 0)
        {
            save_node = par->left;
            par->left = par->left->right;
            free(save_node);
        }

        // Delete's the node if it is a right child.
        else
        {
            save_node = par->right;
            par->right = par->right->right;
            free(save_node);
        }
        return root;
    }
    // This is the case with two children
    // Find the new physical node to delete.
    new_del_node = maxVal(delnode->left);
    char *save_name;
    strcpy(save_name, new_del_node->name);
    save_fine = new_del_node->fine;

    delete (root, save_name);

    // Restore the data to the original node to be deleted.
    strcpy(delnode->name, save_name);
    delnode->fine = save_fine;

    return root;
}

// Helper function for delete()
// Same function as search(), but doesn't take an int* as a parameter
// Returns a pointer to the node with the specified name if it exists
owner *findNode(owner *current_ptr, char *name)
{

    // Check if there are nodes in the tree.
    if (current_ptr != NULL)
    {

        // Check for a match
        if (strcmp(current_ptr->name, name) == 0)
            return current_ptr;

        // Search to the left.
        if (strcmp(current_ptr->name, name) > 0)
            return findNode(current_ptr->left, name);

        // Search to the right.
        else
            return findNode(current_ptr->right, name);
    }
    else
        return NULL; // No node found.
}

// Helper function for delete()
// Returns the parent of the node pointed to by node
owner *parent(owner *root, owner *node)
{
    // Take care of NULL cases.
    if (root == NULL || root == node)
        return NULL;

    // The root is the direct parent of node.
    if (root->left == node || root->right == node)
        return root;

    // Look for node's parent in the left side of the tree.
    if (strcmp(root->name, node->name) > 0)
        return parent(root->left, node);

    // Look for node's parent in the right side of the tree.
    else if (strcmp(root->name, node->name) < 0)
        return parent(root->right, node);

    return NULL; // Catch any other extraneous cases.
}

// Returns 1 if the node is a leaf, otherwise returns 0
int isLeaf(owner *node)
{
    return node->left == NULL && node->right == NULL;
}

// Returns 1 if the node only has a left child, otherwise returns 0
int hasOnlyLeftChild(owner *node)
{
    return node->left != NULL && node->right == NULL;
}

// Returns 1 if the node only has a right child, otherwise returns 0
int hasOnlyRightChild(owner *node)
{
    return node->right != NULL && node->left == NULL;
}

// Returns a pointer to the node storing the maximum value in the tree
owner *maxVal(owner *root)
{
    // Root stores the maximal value.
    if (root->right == NULL)
        return root;

    // The right subtree of the root stores the maximal value.
    else
        return maxVal(root->right);
}

// Searches for a node with the specified name
// Uses pass-by-reference to return the depth of the node if it is found
// Returns a pointer to the found node unless it could not be found
owner *search(owner *current_ptr, char *name, int *depth)
{

    // Check if there are nodes in the tree.
    if (current_ptr != NULL)
    {

        *depth = *depth + 1;
        // Found a match
        if (strcmp(current_ptr->name, name) == 0)
        {
            *depth = *depth - 1; // decrement the depth. No need to count this run as an edge
            return current_ptr;
        }

        // Search to the left.
        if (strcmp(current_ptr->name, name) > 0)
            return search(current_ptr->left, name, depth);

        // Search to the right.
        else
            return search(current_ptr->right, name, depth);
    }
    else
        return NULL;
}

// Inserts a node into the BST based on its name
// Returns a pointer to the root of the tree
owner *insert(owner *root, owner *element)
{

    // Inserting into an empty tree.
    if (root == NULL)
    {
        return element;
    }

    // Tree already has nodes
    else
    {

        // Element comes after the root lexicographically
        if (strcmp(root->name, element->name) < 0)
        {

            // There is a right subtree to insert the node.
            if (root->right != NULL)
                root->right = insert(root->right, element);

            // Place the node directly to the right of root.
            else
                root->right = element;
        }

        // Element comes before the root lexicographically
        else
        {

            // There is a left subtree to insert the node.
            if (root->left != NULL)
                root->left = insert(root->left, element);

            // Place the node directly to the left of root.
            else
                root->left = element;
        }

        // Return the root pointer of the updated tree.
        return root;
    }
}

// Determines the height of a tree
// Returns the height as an int
int height(owner *root)
{

    int left_height, right_height;

    // Went too far down the tree. Step back and don't count this step in the height
    if (root == NULL)
        return -1;

    left_height = height(root->left); // taking the path to the left
    right_height = height(root->right); // taking the path to the right

    // left height is greater, so that defines our height
    if (left_height > right_height)
        return left_height + 1;

    // otherwise, right height will be our height
    return right_height + 1;
}


// Helper function to easily free dynamically allocated memory for the BST
void free_tree(owner *root)
{
    if (root != NULL)
    {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}

// Calculates the average of the fines in the BST
// Returns the average as a double
double average(owner *root)
{

    double count = num_nodes(root);
    double sum = add(root);

    return sum / count;
}

// Adds up the fines in the BST starting at current_ptr
// Returns the sum as an int
int add(owner *current_ptr)
{
    // keep adding up the fines and traverse to the left and right
    if (current_ptr != NULL)
        return current_ptr->fine + add(current_ptr->left) + add(current_ptr->right);
    
    else // reached the end of a branch
        return 0;
}


// Determines the number of nodes in a BST starting at root
// Returns the number of nodes as an int
int num_nodes(owner *root)
{
    // reached the end of a branch
    if (root == NULL)
        return 0;

    // add one to the tally and keep traversing down the tree    
    return 1 + num_nodes(root->left) + num_nodes(root->right);
}

// Selectively adds up fines based on the specified name
// Will only add to the total if it lexicographically equal or less than the name
// Returns the sum as an int
int calc_below(owner *root, char *name)
{

    // Haven't reached the end of the tree
    if (root != NULL)
    {
        // Root->name comes before name lexicographically
        if (strcmp(root->name, name) < 0)
        {
            return root->fine + calc_below(root->left, name) + calc_below(root->right, name); // continue down the tree both directions
        }

        // Root->name is the equal to name lexicographically
        else if (strcmp(root->name, name) == 0)
        {
            return root->fine + calc_below(root->left, name); // only need to traverse left
        }

        // Root->name is greater than name lexicographically, so go left but don't count root's fine
        else
            return calc_below(root->left, name);
    }

    // Reached the end of the tree
    else
        return 0;
}