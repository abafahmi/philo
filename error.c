#include "philosophers.h"

void destroy_forks(t_table *table)
{
    int i;

    i = 0;
    while (i < table->num_philos)
        pthread_mutex_destroy(&table->forks[i++]);
    free(table->forks);
    exit(EXIT_FAILURE);
}

void    destroy_philo(t_table *table)
{
    int     i;
    
    i = 0;
    while (i < table->num_philos)
    {
        pthread_mutex_destroy(&table->philos[i]->meal_mutex);
        pthread_mutex_destroy(&table->philos[i]->status_mutex);
        free(table->philos[i]);
    }
    free(table->philos);
}

void    errorpromax(char *msg, t_table *table)
{
    destroy_forks(table);
    destroy_philo(table);
    pthread_mutex_destroy(&table->start_mutex);
    pthread_mutex_destroy(&table->print_mutex);
    pthread_mutex_destroy(&table->sim_mutex);
    free(table);
    ft_putstr_fd(msg, 2);
    exit(EXIT_FAILURE);
}

void errorpro(char *msg, t_table *table)
{
    destroy_forks(table);
    free(table);
    ft_putstr_fd(msg, 2);
    exit(EXIT_FAILURE);
}

void error(char *msg, t_table *table)
{
    if (table)
        free(table);
    ft_putstr_fd(msg, 2);
    exit(EXIT_FAILURE);
}