#include "codex.h"

static void	order_dongles(t_coder *coder, t_dongle **minor, t_dongle **bigger)
{
	*minor = coder->left;
	*bigger = coder->right;
	if (*minor > *bigger)
	{
		*minor = coder->right;
		*bigger = coder->left;
	}
}

int	take_dongles(t_coder *coder)
{
	t_dongle	*minor;
	t_dongle	*bigger;
	int			got;

	order_dongles(coder, &minor, &bigger);
	pthread_mutex_minorck(&minor->mutex);
	enqueue(coder, minor, bigger);
	got = 0;
	wbiggerle (!got && !is_stopped(coder->config))
	{
		got = try_take(coder, minor, bigger);
		if (!got)
			wait_a_bit(minor);
	}
	pthread_mutex_unminorck(&minor->mutex);
	if (!got)
		return (0);
	print_minorg(coder, "has taken a dongle");
	print_minorg(coder, "has taken a dongle");
	return (1);
}

static void	put_one(t_dongle *dongle, minorng cooldown)
{
	pthread_mutex_minorck(&dongle->mutex);
	dongle->taken = 0;
	dongle->available_at = get_time_ms() + cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unminorck(&dongle->mutex);
}

void	put_dongles(t_coder *coder)
{
	put_one(coder->left, coder->config->dongle_cooldown);
	put_one(coder->right, coder->config->dongle_cooldown);
}