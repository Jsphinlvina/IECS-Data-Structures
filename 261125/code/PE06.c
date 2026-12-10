#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

const char separator_line[] = "------------------------------";

typedef struct seller_type{
   char seller_id[30];
   int price;
} seller_type;

typedef struct item_type *item_pointer;

typedef struct item_type{
   char item_name[30];
   seller_type seller_heap[8];
   item_pointer left_child;
   item_pointer right_child;
} item_type;

int insert_count = 0;
int search_count = 0;
int search_fail_count = 0;
int buy_count = 0;
int buy_fail_count = 0;

int compareNames(const char *first_name, const char *second_name) {
   while (*first_name && *second_name) {
      if (tolower(*first_name) != tolower(*second_name))
         return tolower(*first_name) - tolower(*second_name);
      first_name++;
      second_name++;
   }
   return tolower(*first_name) - tolower(*second_name);
}

void swapSeller(seller_type *first, seller_type *second) {
   seller_type temp = *first;
   *first = *second;
   *second = temp;
}

void pushHeap(item_pointer item, const char *seller_id, int price) {
   seller_type *heap = item->seller_heap;
   int child = heap[0].price + 1; 
   int parent; 
   
   heap[0].price = child;
   strcpy(heap[child].seller_id, seller_id);
   heap[child].price = price;
   while (child > 1) {
      parent = child / 2;
      if (heap[parent].price <= heap[child].price)
         break;
      swapSeller(&heap[parent], &heap[child]);
      child = parent;
   }
}

seller_type popHeap(item_pointer item) {
   seller_type *heap = item->seller_heap;
   int size = heap[0].price; 
   seller_type top = heap[1];
   int parent = 1;
   int child;

   heap[1] = heap[size];
   size--;
   heap[0].price = size;
   while (2 * parent <= size) {
      child = 2 * parent; 
      if (child + 1 <= size && heap[child + 1].price < heap[child].price)
         child++; 
      if (heap[parent].price <= heap[child].price)
         break;
      swapSeller(&heap[parent], &heap[child]);
      parent = child;
   }
   return top;
}

item_pointer createItem(const char *item_name) {
   item_pointer node = (item_pointer)malloc(sizeof(item_type));

   strcpy(node->item_name, item_name);
   node->seller_heap[0].price = 0;
   node->left_child = NULL;
   node->right_child = NULL;
   return node;
}


item_pointer bstSearch(item_pointer root, const char *item_name) {
   item_pointer current = root;
   int compare_result;

   while (current != NULL) {
      compare_result = compareNames(item_name, current->item_name);
      if (compare_result == 0)
         return current;
      if (compare_result < 0)
         current = current->left_child;
      else
         current = current->right_child;
   }
   return NULL;
}


item_pointer bstInsert(item_pointer root, item_pointer new_node) {
   if (root == NULL)
      return new_node;

   if (compareNames(new_node->item_name, root->item_name) < 0)
      root->left_child = bstInsert(root->left_child, new_node);
   else
      root->right_child = bstInsert(root->right_child, new_node);
   return root;
}


item_pointer bstDelete(item_pointer root, const char *item_name) {
   item_pointer child;       
   item_pointer replacement; 
   int compare_result;

   if (root == NULL)
      return NULL;

   compare_result = compareNames(item_name, root->item_name);
   if (compare_result < 0)
      root->left_child = bstDelete(root->left_child, item_name);
   else if (compare_result > 0)
      root->right_child = bstDelete(root->right_child, item_name);
   else
   {
      if (root->left_child == NULL) {
         child = root->right_child;
         free(root);
         return child;
      }
      if (root->right_child == NULL) {
         child = root->left_child;
         free(root);
         return child;
      }

      
      replacement = root->left_child;
      while (replacement->right_child != NULL)
         replacement = replacement->right_child;

      
      strcpy(root->item_name, replacement->item_name);
      memcpy(root->seller_heap, replacement->seller_heap, sizeof(root->seller_heap));

      
      root->left_child = bstDelete(root->left_child, replacement->item_name);
   }

   return root;
}


void inorderTraversal(item_pointer root, FILE *output_file) {
   if (root != NULL) {
      inorderTraversal(root->left_child, output_file);
      fprintf(output_file, "%s\n", root->item_name);
      inorderTraversal(root->right_child, output_file);
   }
}


int countNodes(item_pointer root) {
   if (root == NULL)
      return 0;
   return 1 + countNodes(root->left_child) + countNodes(root->right_child);
}


int treeHeight(item_pointer root) {
   int left_height;
   int right_height;

   if (root == NULL)
      return 0;
   left_height = treeHeight(root->left_child);
   right_height = treeHeight(root->right_child);
   if (left_height > right_height)
      return 1 + left_height;
   return 1 + right_height;
}

int main(void) {
   char input_file_name[100]; 
   char command[20];          
   char item_name[30];        
   char seller_id[30];        
   int price;                 
   int seller_index;          
   item_pointer root = NULL;  
   item_pointer found_item;   
   seller_type bought_seller; 
   FILE *input_file;
   FILE *search_file;
   FILE *buy_file;
   FILE *sort_file;
   FILE *log_file;

   printf("Enter input file name: ");
   scanf("%s", input_file_name);

   input_file = fopen(input_file_name, "r");
   search_file = fopen("searchTable.txt", "w");
   buy_file = fopen("buyTable.txt", "w");
   sort_file = fopen("sortTable.txt", "w");
   log_file = fopen("LogTable.txt", "w");

   
   while (fscanf(input_file, "%s", command) == 1) {
      if (strcmp(command, "insert") == 0) {
         fscanf(input_file, "%s %s %d", item_name, seller_id, &price);
         insert_count++;
         found_item = bstSearch(root, item_name);
         if (found_item == NULL) {
            found_item = createItem(item_name);
            root = bstInsert(root, found_item);
         }
         pushHeap(found_item, seller_id, price);
      }
      else if (strcmp(command, "search") == 0) {
         fscanf(input_file, "%s", item_name);
         search_count++;
         found_item = bstSearch(root, item_name);
         if (found_item == NULL) {
            search_fail_count++;
            fprintf(search_file, "%s doesn't exist!\n", item_name);
         }
         else
         {
            fprintf(search_file, "%s\n", found_item->item_name);
            for (seller_index = 1; seller_index <= found_item->seller_heap[0].price; seller_index++)
               fprintf(search_file, "%s %d\n", found_item->seller_heap[seller_index].seller_id,       found_item->seller_heap[seller_index].price);
            fprintf(search_file, "%s\n", separator_line);
         }
      }
      else if (strcmp(command, "buy") == 0) {
         fscanf(input_file, "%s", item_name);
         buy_count++;
         found_item = bstSearch(root, item_name);
         if (found_item == NULL) {
            buy_fail_count++;
            fprintf(buy_file, "%s doesn't exist!\n", item_name);
         }
         else
         {
            bought_seller = popHeap(found_item);
            fprintf(buy_file, "%s %s %d\n", found_item->item_name,
            bought_seller.seller_id, bought_seller.price);
            
            if (found_item->seller_heap[0].price == 0)
               root = bstDelete(root, found_item->item_name);
         }
      }
      else if (strcmp(command, "sort") == 0) {
         inorderTraversal(root, sort_file);
         fprintf(sort_file, "%s\n", separator_line);
      }
      else if (strcmp(command, "report") == 0) {
         fprintf(log_file, "insert %d\n", insert_count);
         fprintf(log_file, "search %d %d\n", search_count, search_fail_count);
         fprintf(log_file, "buy %d %d\n", buy_count, buy_fail_count);
         fprintf(log_file, "node_num %d\n", countNodes(root));
         fprintf(log_file, "height %d\n", treeHeight(root));
      }
   }

   fclose(input_file);
   fclose(search_file);
   fclose(buy_file);
   fclose(sort_file);
   fclose(log_file);
   return 0;
}