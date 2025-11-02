#include <stdio.h>

void updateSectorStatus(int grid[5][5], int row, int col);
void querySectorStatus(int grid[5][5], int row, int col);
void runSystemDiagnostic(int grid[5][5], int row, int col);

int main() {
    int grid[5][5] = {0};
    int row = 5, col = 5;
    int x = 0;

    do {
        printf("\nIESCO Power Grid Control Panel\n\n");
        printf("1. Update Sector Status\n");
        printf("2. View Sector Information\n");
        printf("3. Run Grid Diagnostic\n");
        printf("4. Exit Program\n");
        printf("Enter your choice: ");
        scanf("%d", &x);

        switch (x) {
            case 1:
                updateSectorStatus(grid, row, col);
                break;
            case 2:
                querySectorStatus(grid, row, col);
                break;
            case 3:
                runSystemDiagnostic(grid, row, col);
                break;
            case 4:
                printf("System shutting down...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (x != 4);

    return 0;
}

void updateSectorStatus(int grid[5][5], int row, int col) {
    int r, c, flag, action;
    printf("Enter sector row (0-%d): ", row - 1);
    scanf("%d", &r);
    printf("Enter sector column (0-%d): ", col - 1);
    scanf("%d", &c);

    if (r<0 || r>=row || c<0 || c>=col) {
        printf("Invalid coordinates.\n");
        return;
    }

    printf("\nStatus Flags:\n");
    printf("0 - Power (1=ON, 0=OFF)\n");
    printf("1 - Overload (1=Overloaded, 0=Normal)\n");
    printf("2 - Maintenance (1=Needed, 0=Not Needed)\n");
    printf("Enter flag to modify (0-2): ");
    scanf("%d", &flag);

    if (flag < 0 || flag > 2) {
        printf("Invalid flag selection.\n");
        return;
    }

    printf("Enter 1 to SET or 0 to CLEAR: ");
    scanf("%d", &action);

    if (action == 1)
        grid[r][c] = grid[r][c] | (1 << flag);
    else if (action == 0)
        grid[r][c] = grid[r][c] & ~(1 << flag);
    else {
        printf("Invalid input.\n");
        return;
    }

    printf("Sector updated successfully.\n");
}

void querySectorStatus(int grid[5][5], int row, int col) {
    int r, c, status;
    printf("Enter sector row (0-%d): ", row - 1);
    scanf("%d", &r);
    printf("Enter sector column (0-%d): ", col - 1);
    scanf("%d", &c);

    if (r<0 || r>= row || c<0 || c>=col) {
        printf("Invalid coordinates.\n");
        return;
    }

    status = grid[r][c];
    printf("\nSector Status Report\n");
    printf("Power: %s\n", (status & 1) ? "ON" : "OFF");
    printf("Overload Warning: %s\n", (status & 2) ? "YES" : "NO");
    printf("Maintenance Required: %s\n", (status & 4) ? "YES" : "NO");
}

void runSystemDiagnostic(int grid[5][5], int row, int col) {
    int i, j, oCount = 0, mCount = 0;
    for (i = 0; i < row; i++) {
        for (j = 0; j < col; j++) {
            if (grid[i][j] & 2)
                oCount++;
            if (grid[i][j] & 4)
                mCount++;
        }
    }
    printf("\nGrid Diagnostic Summary\n");
    printf("Overloaded Sectors: %d\n", oCount);
    printf("Sectors Needing Maintenance: %d\n", mCount);
}

