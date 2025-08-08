#include "philosophers.h"

time_t	get_time(void)
{

        t_timeval tv;
        gettimeofday(&tv, NULL);
        return (((tv.tv_sec * 1000) + (tv.tv_usec / 1000)));
}

t_table *to_atoi(char **av)
{
    t_table *table;

    table = ft_calloc(1, sizeof(t_table));
    if (!table)
            return (NULL);
	table->num_philos = ft_atoi(av[1]);
	table->time_to_die = ft_atoi(av[2]);
	table->time_to_eat = ft_atoi(av[3]);
	table->time_to_sleep = ft_atoi(av[4]);
	if (av[5])
		table->meal_goal = ft_atoi(av[5]);
	else
        table->meal_goal = -1;
    if (table->num_philos <= 0 || table->time_to_die <= 0 || 
            table->time_to_eat <= 0 || table->time_to_sleep <= 0 ||
            (av[5] && table->meal_goal <= 0))
    {
        free(table);
        return (NULL);
    }   
    return(table);
}



void dialectic_dinner(t_table *table)
{
    table->start_time = get_time();
    table->forks = init_forks(table);
    int_mutex(table);
    table->sim_end = false;
    table->philos = init_philos_data(table);
    start_routine(table);
    stop_routine(table);
}

int main(int ac, char **av)
{
    int i;
    t_table *table;

    table = NULL;
    if (ac < 5 || ac > 6)
        error("error : args", table);
    i = 1;
    while (av[i])
        check_args(av[i++]);
    table = to_atoi(av);
    if (!table)
        return (1);
    dialectic_dinner(table);
    errorpromax(NULL, table);
    return(0);
}