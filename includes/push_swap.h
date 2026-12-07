/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alluther <alluther@student.42barcelona.com>+#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 17:58:47 by alluther          #+#    #+#             */
/*   Updated: 2026/11/22 22:45:00 by beatsnahu        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft.h"

/* Return & Status Constants */
# define ERROR -1
# define TRUE 1
# define FALSE -1

/* Algorithm Identifiers */
# define SIMPLE 1
# define MEDIUM 2
# define COMPLEX 4
# define ADAPTATIVE 8

/* Medium Algorithm Specific Data */
typedef struct s_medium
{
	int				bucket_size;
	int				current_max;
}					t_medium;

/* Shared Statistics and Execution Parameters */
typedef struct s_data
{
	int				stack_len;
	int				algorithm;
	int				bench_flag;
	float			disorder;
	int				sa;
	int				sb;
	int				ss;
	int				pa;
	int				pb;
	int				ra;
	int				rb;
	int				rr;
	int				rra;
	int				rrb;
	int				rrr;
	t_medium		*medium_data;
}					t_data;

/* Circular Doubly-Linked List Node */
typedef struct s_stack
{
	int				value;
	int				index;
	t_data			*alg_data;
	struct s_stack	*next;
	struct s_stack	*previous;
}					t_stack;

/* ========================================================================= */
/*                          PARSING (srcs/parsing/)                          */
/* ========================================================================= */

/* argument_validator.c */
int		flags_validator(char **av);
int		calculate_flag_index(int flags);
int		*imput_stack_process(int ac, char **av, int flags);

/* space_treatment.c */
int		spacer(const char *str, int i);
void	p_front_space_remover(char **str);
void	p_back_space_remover(char **str);
void	trim_spaces(char **av);

/* ft_atoi_hardened.c */
int		ft_atoi_ok(const char *str, int *ok);

/* ========================================================================= */
/*                     STACK MANAGEMENT (srcs/stack/)                        */
/* ========================================================================= */

/* create_list.c */
t_stack	*create_the_stack(int len, int *array);

/* free_stack.c */
void	free_stack(t_stack **stack);
void	free_stacks(t_stack **a, t_stack **b);

/* indexer.c */
void	indexer(t_stack **stack);

/* utils.c */
int		ft_strcmp(char *s1, char *s2);
int		*check_repeated_numbers(int len, int *nbr_array);
int		ft_sqrt(int n);
int		stack_size(t_stack *stack);
void	print_stack(t_stack *stack);

/* print_bench.c */
void	print_bench(t_stack *stack);

/* ========================================================================= */
/*                         OPERATIONS (srcs/moves/)                          */
/* ========================================================================= */

/* swap_moves.c */
void	sa(t_stack **a);
void	sb(t_stack **b);
void	ss(t_stack **a, t_stack **b);

/* push_moves.c */
void	pa(t_stack **a, t_stack **b);
void	pb(t_stack **a, t_stack **b);

/* rotate_moves.c */
void	ra(t_stack **a);
void	rb(t_stack **b);
void	rr(t_stack **a, t_stack **b);

/* r_rotate_moves.c */
void	rra(t_stack **a);
void	rrb(t_stack **b);
void	rrr(t_stack **a, t_stack **b);

/* ========================================================================= */
/*                        ALGORITHMS (srcs/algorithms/)                      */
/* ========================================================================= */

/* disorder.c */
float	compute_disorder(t_stack **a);

/* three_nums.c */
void	sort_three(t_stack **a);

/* simple.c */
void	sort_simple(t_stack **a, t_stack **b);

/* medium.c */
void	sort_medium(t_stack **a, t_stack **b);

/* complex.c */
void	sort_complex(t_stack **a, t_stack **b);

/* adaptative.c */
void	sort_adaptative(t_stack **a, t_stack **b);

#endif
