# PostgreSQL Development Guide

This guide covers the PostgreSQL-specific weeks (Months 7-12) of the learning plan.

## Month 7: Database Fundamentals & Building PostgreSQL

### Week 28: Building PostgreSQL from Source

#### Prerequisites
- C compiler (GCC or Clang)
- Git
- Development tools (make, autoconf, etc.)

#### Steps to Build PostgreSQL

```bash
# 1. Clone PostgreSQL repository
git clone https://github.com/postgres/postgres.git
cd postgres

# 2. Checkout a stable version (recommended for learning)
git checkout REL_16_1  # or latest stable

# 3. Configure build
./configure --prefix=$HOME/postgres --enable-debug --enable-cassert

# 4. Compile
make -j4  # Use -jN for parallel build (N = number of cores)

# 5. Install (optional, for system-wide install)
make install

# 6. Initialize database cluster
$HOME/postgres/bin/initdb -D $HOME/postgres_data

# 7. Start PostgreSQL
$HOME/postgres/bin/postgres -D $HOME/postgres_data
```

#### Debugging Setup

```bash
# Compile with debug symbols (already done with --enable-debug)
# Use GDB to debug
gdb --args ./postgres -D $HOME/postgres_data

# In GDB:
(gdb) break ExecutorRun
(gdb) run
(gdb) continue
```

### Week 27: PostgreSQL Architecture Overview

#### Key Directories
- `src/backend/` - Core database engine
- `src/include/` - Header files
- `src/backend/executor/` - Query execution
- `src/backend/optimizer/` - Query planner
- `src/backend/storage/` - Storage layer
- `src/backend/access/` - Access methods (indexes)

#### Process Model
- One postmaster process
- One backend process per connection
- Background worker processes
- WAL writer, checkpointer, etc.

## Month 9: PostgreSQL Development Tools

### Week 33: PostgreSQL Coding Standards

#### Style Guide
- Indentation: 4 spaces (no tabs)
- Line length: 80 characters (soft limit)
- Function names: lowercase with underscores
- Type names: PascalCase
- Constants: UPPER_CASE

#### Example
```c
/*
 * Function comment describing what it does
 */
static int
process_tuple(TupleTableSlot *slot, EState *estate)
{
    int         result;
    ExprContext *econtext;

    /* Check for NULL */
    if (slot == NULL)
        return -1;

    /* Process tuple */
    econtext = GetPerTupleExprContext(estate);
    result = ExecEvalExpr(...);

    return result;
}
```

### Week 34: Testing in PostgreSQL

#### Running Tests
```bash
cd postgres/src/test/regress
make check
```

#### Writing Tests
- Tests go in `src/test/regress/sql/`
- Expected output in `src/test/regress/expected/`
- Use `\set` and `\echo` for test setup

### Week 35: Debugging PostgreSQL

#### Using GDB
```bash
# Attach to running backend
psql -c "SELECT pg_backend_pid()"  # Get PID
gdb -p <PID>

# Or start with GDB
gdb --args postgres -D $HOME/postgres_data
```

#### Logging
```c
elog(DEBUG1, "Debug message: %d", value);
ereport(ERROR,
        (errcode(ERRCODE_INVALID_PARAMETER_VALUE),
         errmsg("Error message")));
```

### Week 36: Git Workflow for PostgreSQL

#### Creating Patches
```bash
# 1. Create feature branch
git checkout -b my-feature

# 2. Make changes
# ... edit files ...

# 3. Commit with proper message
git commit -m "Add feature X

Description of what the patch does.

Discussion: Why this change is needed.
"

# 4. Generate patch
git format-patch master

# 5. Send to pgsql-hackers mailing list
git send-email *.patch
```

#### Commit Message Format
```
Short summary (50 chars or less)

Longer description explaining what and why.

Discussion section for design decisions.
```

## Month 10: First Contributions

### Week 37: Documentation Contributions

#### Finding Documentation Issues
- Check PostgreSQL wiki for TODO items
- Look for outdated documentation
- Find unclear explanations

#### Documentation Structure
- `doc/src/sgml/` - Source documentation
- Written in SGML/XML
- Use `make -C doc/src/sgml html` to build

#### Example Documentation Patch
```xml
<para>
  This function processes tuples in the given relation.
  It returns the number of processed tuples.
</para>
```

### Week 38: Bug Fixes

#### Finding Beginner-Friendly Bugs
- Check PostgreSQL commitfest
- Look for bugs tagged "beginner-friendly"
- Check pgsql-bugs mailing list

#### Bug Fix Process
1. Reproduce the bug
2. Identify root cause
3. Write fix
4. Add test case
5. Submit patch

## Resources

### Essential Links
- PostgreSQL Source: https://github.com/postgres/postgres
- Documentation: https://www.postgresql.org/docs/
- pgsql-hackers: https://www.postgresql.org/list/pgsql-hackers/
- Commitfest: https://commitfest.postgresql.org/

### Books
- "PostgreSQL: Up and Running" by Regina Obe and Leo Hsu
- "PostgreSQL Internals" (online book)

### Key Files to Study
- `src/backend/executor/execMain.c` - Main executor
- `src/backend/optimizer/plan/planner.c` - Query planner
- `src/backend/storage/buffer/bufmgr.c` - Buffer manager
- `src/backend/access/heap/heapam.c` - Heap access methods

## Next Steps

After completing these weeks:
1. Continue making small contributions
2. Specialize in one subsystem
3. Participate actively in pgsql-hackers
4. Aim for commit access (long-term goal)
