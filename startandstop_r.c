#include "philosophers.h"

void    start_routine(t_table *table)
{
    int i;
    pthread_t supervisor;

    i = 0;
    while (i < table->num_philos)
    {
        if (pthread_create(&table->philos[i]->thread, NULL,
                &routine, table->philos[i]) != 0)
                errorpromax("Error Create thraed", table);
        i++;
    }
    if (table->num_philos > 1)
    {
        if (pthread_create(&supervisor, NULL, 
                supervisor_routin, table) != 0)
                errorpromax("Error Create thraed", table);
        table->supervisor = supervisor;
    }
}

void	stop_routine(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philos)
	{
		if (pthread_join(table->philos[i]->thread, NULL))
            errorpromax("Error Join thraed", table);
		i++;
	}
    if (table->num_philos > 1)
    {
        if (pthread_join(table->supervisor, NULL))
            errorpromax("Error Join thraed", table);
    }
}