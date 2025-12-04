#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "list.h"

list_t *list_alloc() {
    list_t *l = malloc(sizeof(list_t));
    l->head = NULL;
    return l;
}

void list_free(list_t *l) {
    node_t *curr = l->head;
    while (curr) {
        node_t *tmp = curr;
        curr = curr->next;
        free(tmp);
    }
    free(l);
}

int list_length(list_t *l) {
    int len = 0;
    node_t *curr = l->head;
    while (curr) {
        len++;
        curr = curr->next;
    }
    return len;
}

void list_add_to_front(list_t *l, elem value) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = l->head;
    l->head = new_node;
}

void list_add_to_back(list_t *l, elem value) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = NULL;
    if (!l->head) {
        l->head = new_node;
        return;
    }
    node_t *curr = l->head;
    while (curr->next)
        curr = curr->next;
    curr->next = new_node;
}

void list_add_at_index(list_t *l, elem value, int index) {
    if (index == 0) {
        list_add_to_front(l, value);
        return;
    }
    node_t *curr = l->head;
    for (int i = 0; curr && i < index - 1; i++)
        curr = curr->next;
    if (!curr) return;
    node_t *new_node = malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = curr->next;
    curr->next = new_node;
}

elem list_remove_from_front(list_t *l) {
    if (!l->head) return -1;
    node_t *tmp = l->head;
    elem val = tmp->value;
    l->head = tmp->next;
    free(tmp);
    return val;
}

elem list_remove_from_back(list_t *l) {
    if (!l->head) return -1;
    node_t *curr = l->head;
    node_t *prev = NULL;
    while (curr->next) {
        prev = curr;
        curr = curr->next;
    }
    elem val = curr->value;
    if (prev)
        prev->next = NULL;
    else
        l->head = NULL;
    free(curr);
    return val;
}

elem list_remove_at_index(list_t *l, int index) {
    if (!l->head) return -1;
    if (index == 0) return list_remove_from_front(l);
    node_t *curr = l->head;
    for (int i = 0; curr->next && i < index - 1; i++)
        curr = curr->next;
    if (!curr->next) return -1;
    node_t *tmp = curr->next;
    elem val = tmp->value;
    curr->next = tmp->next;
    free(tmp);
    return val;
}

bool list_is_in(list_t *l, elem value) {
    node_t *curr = l->head;
    while (curr) {
        if (curr->value == value) return true;
        curr = curr->next;
    }
    return false;
}

elem list_get_elem_at(list_t *l, int index) {
    node_t *curr = l->head;
    for (int i = 0; curr && i < index; i++)
        curr = curr->next;
    if (!curr) return -1;
    return curr->value;
}

int list_get_index_of(list_t *l, elem value) {
    node_t *curr = l->head;
    int idx = 0;
    while (curr) {
        if (curr->value == value) return idx;
        curr = curr->next;
        idx++;
    }
    return -1;
    }

    if (!l || !l->head) {
        // Return a string containing "[]" for an empty list
        char *str = (char *)malloc(3);
        if (str) strcpy(str, "[]");
        return str;
    }

    // Rough size estimate: length * (max digits in int + comma + space) + brackets + null terminator
    int len = list_length(l);
    // Allocate buffer large enough for the string. 15 is a safe upper limit for int representation + separator.
    int est_size = len * 15 + 3; 
    char *result = (char *)malloc(est_size);
    if (!result) return NULL; 
    
    // Start the string with the opening bracket
    result[0] = '\0'; // Initialize as empty string
    strcat(result, "[");

    node_t *current = l->head;
    char buffer[20]; // Temp buffer for integer to string conversion

    while (current != NULL) {
        // Convert integer value to string
        snprintf(buffer, sizeof(buffer), "%d", current->value);
        
        // FIX: Concatenate the formatted value (in 'buffer') onto the main result string
        strcat(result, buffer); 

        // Add separator if it's not the last element
        if (current->next != NULL) {
            strcat(result, ", ");
        }
        current = current->next;
    }

    // End with ']'
    strcat(result, "]");
    return result;
}

/*char* listToString(list_t *l) {
    static char buf[1024];
    buf[0] = '\0';
    node_t *curr = l->head;
    while (curr) {
        char tmp[32];
        sprintf(tmp, "%d ", curr->value);
        curr = curr->next;
    }
    return buf;
}
