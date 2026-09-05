/* Derived by derive_layouts.py from btf.elf
 * sha256=7be1bedcc442eafd5bf6b371cc14635d55cbffffb227045f4f0092d37fce9aaa
 * pahole v1.30
 * VERIFY each value before use; __randomize_layout structs are per-build. */
#define FAKE_WAITER_PI_TREE_ENTRY_OFF 0x18  /* rt_mutex_waiter.pi_tree_entry */
#define FAKE_WAITER_TASK_OFF 0x30  /* rt_mutex_waiter.task */
#define FAKE_WAITER_LOCK_OFF 0x38  /* rt_mutex_waiter.lock */
#define FAKE_WAITER_WAKE_STATE_OFF 0x40  /* rt_mutex_waiter.wake_state */
#define FAKE_WAITER_PRIO_OFF 0x44  /* rt_mutex_waiter.prio */
#define FAKE_WAITER_DEADLINE_OFF 0x48  /* rt_mutex_waiter.deadline */
#define FAKE_WAITER_WW_CTX_OFF 0x50  /* rt_mutex_waiter.ww_ctx */
#define FAKE_WAITER_LAYOUT_SIZE 0x58  /* sizeof(struct rt_mutex_waiter) */
#define FAKE_TASK_USAGE_OFF 0x38  /* task_struct.usage */
#define FAKE_TASK_PRIO_OFF 0x7c  /* task_struct.prio */
#define FAKE_TASK_NORMAL_PRIO_OFF 0x84  /* task_struct.normal_prio */
#define FAKE_TASK_TASK_GROUP_OFF 0x400  /* task_struct.sched_task_group */
#define FAKE_TASK_PI_LOCK_OFF 0x884  /* task_struct.pi_lock */
#define FAKE_TASK_PI_WAITERS_OFF 0x898  /* task_struct.pi_waiters */
#define FAKE_TASK_PI_TOP_TASK_OFF 0x8a8  /* task_struct.pi_top_task */
#define FAKE_TASK_PI_BLOCKED_ON_OFF 0x8b0  /* task_struct.pi_blocked_on */
#define FAKE_TASK_CRED_OFF 0x798  /* task_struct.cred */
#define FAKE_TASK_REAL_CRED_OFF 0x790  /* task_struct.real_cred */
#define CFG_PAGE_OFF 0x10  /* configfs_buffer.page */
#define CFG_NEEDS_READ_FILL_OFF 0x50  /* configfs_buffer.needs_read_fill */
#define CFG_BIN_BUFFER_OFF 0x58  /* configfs_buffer.bin_buffer */
#define CFG_BIN_BUFFER_SIZE_OFF 0x60  /* configfs_buffer.bin_buffer_size */
#define CFG_CB_MAX_SIZE_OFF 0x64  /* configfs_buffer.cb_max_size */
#define WQ_DFL_PWQ_OFF 0xb0  /* workqueue_struct.dfl_pwq */
#define PWQ_POOL_OFF 0x0  /* pool_workqueue.pool */
#define PWQ_WQ_OFF 0x8  /* pool_workqueue.wq */
#define PWQ_WORK_COLOR_OFF 0x10  /* pool_workqueue.work_color */
#define PWQ_REFCNT_OFF 0x18  /* pool_workqueue.refcnt */
#define PWQ_NR_IN_FLIGHT_OFF 0x1c  /* pool_workqueue.nr_in_flight */
#define PWQ_NR_ACTIVE_OFF 0x5c  /* pool_workqueue.nr_active */
#define PWQ_MAX_ACTIVE_OFF 0x60  /* pool_workqueue.max_active */
#define POOL_WORKLIST_OFF 0x20  /* worker_pool.worklist */
#define POOL_NR_IDLE_OFF 0x34  /* worker_pool.nr_idle */
#define WORK_DATA_OFF 0x0  /* work_struct.data */
#define WORK_ENTRY_OFF 0x8  /* work_struct.entry */
#define WORK_FUNC_OFF 0x18  /* work_struct.func */
#define STRUCT_PAGE_SIZE 0x40  /* sizeof(struct page) */
#define STRUCT_PAGE_COMPOUND_HEAD_OFF 0x8  /* page.compound_head */
#define STRUCT_SLAB_CACHE_OFF 0x18  /* page.slab_cache */
#define MM_STRUCT_SZ 0x3e0  /* sizeof(struct mm_struct) */
#define FOPS_LLSEEK_OFF 0x8  /* file_operations.llseek */
#define FOPS_READ_OFF 0x10  /* file_operations.read */
#define FOPS_WRITE_OFF 0x18  /* file_operations.write */
#define FOPS_READ_ITER_OFF 0x20  /* file_operations.read_iter */
#define FOPS_WRITE_ITER_OFF 0x28  /* file_operations.write_iter */
#define FOPS_IOCTL_OFF 0x50  /* file_operations.unlocked_ioctl */
#define FOPS_COMPAT_IOCTL_OFF 0x58  /* file_operations.compat_ioctl */
#define FOPS_MMAP_OFF 0x60  /* file_operations.mmap */
#define FOPS_OPEN_OFF 0x70  /* file_operations.open */
#define FOPS_RELEASE_OFF 0x80  /* file_operations.release */
#define FOPS_SPLICE_READ_OFF 0xc8  /* file_operations.splice_read */
#define FOPS_SHOW_FDINFO_OFF 0xe0  /* file_operations.show_fdinfo */
#define FOPS_SIZEOF 0x120  /* sizeof(struct file_operations) */
