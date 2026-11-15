
void test_display_free_zbuf(TestContext *ctx)
{
    // The display the test ROM's console opened: its size is the Z-buffer's
    const uint32_t w = display_get_width(), h = display_get_height();
    ASSERT(w && h, "the display is open");

    heap_stats_t before, with, after;
    sys_get_heap_stats(&before);

    surface_t *z = display_get_zbuf();
    void *first = z->buffer;
    ASSERT(first != NULL, "no Z-buffer was allocated");
    DEFER(display_free_zbuf());
    ASSERT_EQUAL_UNSIGNED(z->width, w, "the Z-buffer has the display's width");
    ASSERT_EQUAL_UNSIGNED(z->height, h, "the Z-buffer has the display's height");
    sys_get_heap_stats(&with);
    ASSERT_EQUAL_SIGNED(with.used - before.used, (int)(w * h * 2), "the Z-buffer took its size of the heap");

    display_free_zbuf();
    sys_get_heap_stats(&after);
    ASSERT_EQUAL_SIGNED(after.used, before.used, "freeing the Z-buffer gave its memory back");

    display_free_zbuf();   // nothing allocated: nothing happens
    sys_get_heap_stats(&after);
    ASSERT_EQUAL_SIGNED(after.used, before.used, "freeing it twice gave nothing more back");

    z = display_get_zbuf();
    ASSERT(z->buffer == first, "the Z-buffer allocated again took the same memory");
}
