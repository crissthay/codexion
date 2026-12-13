#include "codex.h"

int	take_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	first = coder->left;
	second = coder->right;
	if (coder->id % 2 == 0)
	{
		first = coder->right;
		second = coder->left;
	}
	if (!take_one(coder, first))
		return (0);
	print_log(coder, "has taken a dongle");
	if (!take_one(coder, second))
		return (0);
	print_log(coder, "has taken a dongle");
	return (1);
}

void	put_dongles(t_coder *coder)
{
	put_one(coder->left, coder->config->dongle_cooldown);
	put_one(coder->right, coder->config->dongle_cooldown);
}
