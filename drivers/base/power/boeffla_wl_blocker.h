/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _BOEFFLA_WL_BLOCKER_H
#define _BOEFFLA_WL_BLOCKER_H

#define BOEFFLA_WL_BLOCKER_VERSION "1.1.0"
#define LIST_WL_DEFAULT ""
#define LENGTH_LIST_WL 1024
#define LENGTH_LIST_WL_DEFAULT 256
#define LENGTH_LIST_WL_SEARCH (LENGTH_LIST_WL + LENGTH_LIST_WL_DEFAULT + 5)

extern bool wl_blocker_active;
extern char list_wl_search[LENGTH_LIST_WL_SEARCH];

#endif
