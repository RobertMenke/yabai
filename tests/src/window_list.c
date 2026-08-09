static inline void init_test_window_list(struct window_manager *wm, struct window *window_list, int window_count)
{
    memset(wm, 0, sizeof(struct window_manager));
    table_init(&wm->window, 150, hash_wm, compare_wm);

    for (int i = 0; i < window_count; ++i) {
        window_manager_add_window(wm, &window_list[i]);
    }
}

TEST_FUNC(window_list_is_resolved,
{
    struct window window_list[2];
    memset(window_list, 0, sizeof(window_list));
    window_list[0].id = 100;
    window_list[1].id = 200;

    struct window_manager wm;
    init_test_window_list(&wm, window_list, 2);

    uint32_t query[2];

    query[0] = 100;
    query[1] = 200;
    bool t1 = window_manager_window_list_is_resolved(&wm, query, 2);
    TEST_CHECK(t1, true);

    query[0] = 100;
    query[1] = 300;
    bool t2 = window_manager_window_list_is_resolved(&wm, query, 2);
    TEST_CHECK(t2, false);

    query[0] = 300;
    bool t3 = window_manager_window_list_is_resolved(&wm, query, 1);
    TEST_CHECK(t3, false);

    bool t4 = window_manager_window_list_is_resolved(&wm, query, 0);
    TEST_CHECK(t4, true);
});
