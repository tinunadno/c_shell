#pragma once

#include "utils/execution_rutins/process_executor.h"
#include "components/parsing/execution_tree/execution_utils/execution_utils.h"
#include "components/parsing/execution_tree/execution_tree.h"

int execute_node(struct process_input* inp, struct execution_node* e_node);