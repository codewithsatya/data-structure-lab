// Kalnirnay: Conversion from Gregorian to Hindi calendar. 
#include <stdio.h>

int main() {
    int day, month, year;
    int vs_year;
    char *hindi_month;

    printf("Enter Gregorian Date (DD MM YYYY): ");
    scanf("%d %d %d", &day, &month, &year);

    // Vikram Samvat is roughly 57 years ahead
    vs_year = year + 57;

    // Mapping Hindi months with approximate dates
    if ((month == 3 && day >= 15) || (month == 4 && day <= 13))
        hindi_month = "Chaitra";
    else if ((month == 4 && day >= 14) || (month == 5 && day <= 14))
        hindi_month = "Vaishakh";
    else if ((month == 5 && day >= 15) || (month == 6 && day <= 14))
        hindi_month = "Jyeshtha";
    else if ((month == 6 && day >= 15) || (month == 7 && day <= 15))
        hindi_month = "Ashadha";
    else if ((month == 7 && day >= 16) || (month == 8 && day <= 15))
        hindi_month = "Shravan";
    else if ((month == 8 && day >= 16) || (month == 9 && day <= 15))
        hindi_month = "Bhadrapada";
    else if ((month == 9 && day >= 16) || (month == 10 && day <= 16))
        hindi_month = "Ashwin";
    else if ((month == 10 && day >= 17) || (month == 11 && day <= 15))
        hindi_month = "Kartik";
    else if ((month == 11 && day >= 16) || (month == 12 && day <= 15))
        hindi_month = "Margashirsha";
    else if ((month == 12 && day >= 16) || (month == 1 && day <= 13))
        hindi_month = "Paush";
    else if ((month == 1 && day >= 14) || (month == 2 && day <= 12))
        hindi_month = "Magh";
    else
        hindi_month = "Phalgun";

    printf("\n===== HINDI CALENDAR (KALNIRNAY STYLE) =====\n");
    printf("Gregorian Date : %02d-%02d-%d\n", day, month, year);
    printf("Vikram Samvat  : %d\n", vs_year);
    printf("Hindi Month    : %s\n", hindi_month);
    
    return 0;
}

// design a system to optimize irrigation scheduling based on crop type, soil moisture, and weather.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_ZONES 50
#define SLOTS 24  // hourly slots for next 24 hours

typedef struct {
    int id;
    char name[32];
    double area_m2;        // area in m^2
    double Kc;             // crop coefficient
    double root_depth_mm;  // root zone depth in mm
    double field_capacity_mm; // available water at field capacity in mm
    double wilting_point_mm;  // available water at wilting point in mm
    double current_moisture_pct; // current moisture as percentage of RAW (0-100)
    double target_moisture_pct;  // desired moisture percent to refill to (0-100)
} Zone;

typedef struct {
    double ET0_24h_mm;     // reference evapotranspiration next 24h (mm)
    double forecast_rain_mm; // expected rainfall next 24h (mm)
} Weather;

typedef struct {
    int zone_id;
    double required_mm; // mm required
    double liters;      // liters required
    double duration_min; // minutes needed
    int scheduled;      // 0=no,1=yes
    int slot;           // scheduled slot (0..SLOTS-1)
} IrrRequest;

// helper: compute available water in root zone (RAW = root_depth * (field_capacity - wilting_point)/100?)
// We'll assume field_capacity_mm and wilting_point_mm are given per zone for root zone.
double compute_RAW_mm(Zone *z) {
    // If user provided field_capacity_mm and wilting_point_mm already in mm for root zone, RAW = FC - WP
    double raw = z->field_capacity_mm - z->wilting_point_mm;
    if (raw < 0) raw = 0;
    return raw;
}

int main() {
    int n;
    Zone zones[MAX_ZONES];
    IrrRequest reqs[MAX_ZONES];
    Weather weather;

    printf("=== Irrigation Scheduling System ===\n");
    printf("Enter number of zones (max %d): ", MAX_ZONES);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_ZONES) {
        printf("Invalid number of zones.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        zones[i].id = i;
        printf("\n--- Zone %d ---\n", i);
        printf("Name: "); scanf("%31s", zones[i].name);
        printf("Area (m^2): "); scanf("%lf", &zones[i].area_m2);
        printf("Crop coefficient Kc (e.g., 0.9): "); scanf("%lf", &zones[i].Kc);
        printf("Root depth (mm): "); scanf("%lf", &zones[i].root_depth_mm);
        printf("Field capacity (mm for root zone): "); scanf("%lf", &zones[i].field_capacity_mm);
        printf("Wilting point (mm for root zone): "); scanf("%lf", &zones[i].wilting_point_mm);
        printf("Current moisture (%% of RAW, 0-100): "); scanf("%lf", &zones[i].current_moisture_pct);
        printf("Target moisture (%% of RAW to refill, e.g., 80): "); scanf("%lf", &zones[i].target_moisture_pct);
        // sanitize
        if (zones[i].current_moisture_pct < 0) zones[i].current_moisture_pct = 0;
        if (zones[i].current_moisture_pct > 100) zones[i].current_moisture_pct = 100;
        if (zones[i].target_moisture_pct < 0) zones[i].target_moisture_pct = 0;
        if (zones[i].target_moisture_pct > 100) zones[i].target_moisture_pct = 100;
    }

    printf("\n--- Weather Inputs (next 24h forecast) ---\n");
    printf("ET0 (mm over next 24h) : "); scanf("%lf", &weather.ET0_24h_mm);
    printf("Expected rainfall (mm over next 24h) : "); scanf("%lf", &weather.forecast_rain_mm);

    double pump_flow_Lpm;
    double app_efficiency; // fraction 0-1 (account sprinklers/drip losses)
    printf("\nPump flow capacity (L/min): "); scanf("%lf", &pump_flow_Lpm);
    printf("Application efficiency (0-1) (e.g., drip = 0.85): "); scanf("%lf", &app_efficiency);
    if (app_efficiency <= 0 || app_efficiency > 1) app_efficiency = 0.8; // default

    // Prepare requests
    for (int i = 0; i < n; i++) {
        // ETc = Kc * ET0 (mm)
        double ETc_mm = zones[i].Kc * weather.ET0_24h_mm;

        // RAW (available water in root zone)
        double RAW_mm = compute_RAW_mm(&zones[i]);
        if (RAW_mm <= 0) RAW_mm = zones[i].root_depth_mm * 0.2; // fallback assumption

        // current available water (mm) relative to RAW
        double current_aw_mm = (zones[i].current_moisture_pct / 100.0) * RAW_mm;
        double target_aw_mm  = (zones[i].target_moisture_pct / 100.0) * RAW_mm;

        // Expected supply from rain (assume infiltration factor = 0.8)
        double rain_supply_mm = weather.forecast_rain_mm * 0.8;

        // Required net to reach target after accounting ETc and rain
        // Simple water balance over next 24h:
        // new_aw = current_aw + rain_supply + irrigation - ETc
        // we want new_aw >= target_aw  => irrigation >= target_aw - current_aw - rain_supply + ETc
        double required_mm = target_aw_mm - current_aw_mm - rain_supply_mm + ETc_mm;

        // Ensure non-negative. small threshold
        if (required_mm < 2.0) required_mm = 0.0; // skip tiny irrigation <2 mm

        // Convert mm to liters: liters = area (m2) * mm (mm) / 1 => area * mm
        // (because 1 mm over 1 m^2 = 1 liter)
        double liters = zones[i].area_m2 * required_mm;

        // Account for application efficiency: actual water to apply = liters / efficiency
        double applied_liters = (app_efficiency > 0) ? liters / app_efficiency : liters;

        // Duration (minutes) = applied_liters / pump_flow_Lpm
        double duration_min = (pump_flow_Lpm > 0) ? applied_liters / pump_flow_Lpm : 0.0;

        reqs[i].zone_id = zones[i].id;
        reqs[i].required_mm = required_mm;
        reqs[i].liters = applied_liters;
        reqs[i].duration_min = duration_min;
        reqs[i].scheduled = 0;
        reqs[i].slot = -1;
    }

    // Print computed requirements
    printf("\n--- Computed irrigation requirements (next 24h) ---\n");
    for (int i = 0; i < n; i++) {
        printf("Zone %d (%s): required_mm=%.2f mm, liters=%.2f L, duration=%.1f min\n",
            reqs[i].zone_id, zones[i].name, reqs[i].required_mm, reqs[i].liters, reqs[i].duration_min);
    }

    // Scheduler: Greedy allocation into hourly slots ensuring pump capacity constraint.
    // Constraint per slot: sum of concurrent L/min demands <= pump_flow_Lpm
    // We'll convert each request's duration into minutes and schedule it into slots:
    // - For simplicity assume irrigation within a slot will use pump_flow_Lpm when running.
    // - We'll allocate whole duration to a starting slot; enforce that total minutes of irrigation per slot do not exceed 60 minutes
    // Alternative more complex packing is possible (split durations across slots). We'll implement splitting across slots.

    // slot_usage_minutes[t] = total minutes of pumping used in slot t (0..23)
    double slot_usage_minutes[SLOTS] = {0};

    // For each request, we try to place it into earliest slots (0..SLOTS-1), possibly splitting across slots
    for (int i = 0; i < n; i++) {
        double remaining = reqs[i].duration_min;
        if (remaining <= 0 || reqs[i].required_mm <= 0) {
            reqs[i].scheduled = 0;
            continue;
        }

        // Try to allocate across slots; record first slot where irrigation starts
        int first_slot = -1;
        for (int slot = 0; slot < SLOTS && remaining > 0.01; slot++) {
            // available minutes in this slot = 60 - slot_usage_minutes[slot]
            double avail = 60.0 - slot_usage_minutes[slot];
            if (avail <= 0.01) continue;
            // allocate min(avail, remaining)
            double alloc = (avail < remaining) ? avail : remaining;

            // Accept allocation: increment slot usage
            slot_usage_minutes[slot] += alloc;
            remaining -= alloc;

            if (first_slot == -1) first_slot = slot;
        }

        if (remaining <= 0.01 && first_slot != -1) {
            reqs[i].scheduled = 1;
            reqs[i].slot = first_slot;
        } else {
            // Could not schedule fully due to capacity limits
            reqs[i].scheduled = 0;
            reqs[i].slot = -1;
        }
    }

    // Output schedule summary
    printf("\n--- Schedule Summary (greedy hourly packing) ---\n");
    for (int i = 0; i < n; i++) {
        if (reqs[i].required_mm <= 0) {
            printf("Zone %d (%s): NO irrigation needed\n", reqs[i].zone_id, zones[i].name);
        } else if (reqs[i].scheduled) {
            printf("Zone %d (%s): scheduled starting slot %02d:00, duration ~%.1f min (may be split across slots)\n",
                reqs[i].zone_id, zones[i].name, reqs[i].slot, reqs[i].duration_min);
        } else {
            printf("Zone %d (%s): COULD NOT SCHEDULE due to capacity limits (required %.1f min)\n",
                reqs[i].zone_id, zones[i].name, reqs[i].duration_min);
        }
    }

    // Print slot usages
    printf("\nHourly slot usage (minutes used / 60):\n");
    for (int s = 0; s < SLOTS; s++) {
        printf("%02d:00 - %02d:00 : %.1f / 60 min\n", s, (s+1)%24, slot_usage_minutes[s]);
    }

    printf("\nNotes:\n");
    printf("- This is a simplified allocator: it may split a zone's run across hours if needed.\n");
    printf("- Extend by adding priorities (crop criticality), pump on/off times, and per-zone flow limits.\n");
    printf("- To read sensor/weather data automatically, replace inputs with file/network readers.\n");
    printf("\nDone.\n");

    return 0;
}

//  queue-driven system to simulate the movement of planets across zodiac signs. 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 12         // 12 Zodiac signs
#define SIZE 50        // Max queue size

// Structure for Planet
typedef struct {
    char name[20];
    int zodiacIndex;   // 0–11
} Planet;

// Queue structure
typedef struct {
    Planet data[SIZE];
    int front, rear;
} Queue;

void initQueue(Queue *q) {
    q->front = q->rear = -1;
}

int isFull(Queue *q) {
    return (q->rear + 1) % SIZE == q->front;
}

int isEmpty(Queue *q) {
    return q->front == -1;
}

void enqueue(Queue *q, Planet p) {
    if (isFull(q)) {
        printf("Queue is full! Cannot enqueue.\n");
        return;
    }
    if (q->front == -1)
        q->front = 0;

    q->rear = (q->rear + 1) % SIZE;
    q->data[q->rear] = p;
}

Planet dequeue(Queue *q) {
    Planet p;
    if (isEmpty(q)) {
        printf("Queue empty! Returning dummy planet.\n");
        strcpy(p.name, "None");
        p.zodiacIndex = -1;
        return p;
    }

    p = q->data[q->front];

    if (q->front == q->rear)   // one element
        q->front = q->rear = -1;
    else
        q->front = (q->front + 1) % SIZE;

    return p;
}

void display(Queue *q, const char *zodiac[]) {
    if (isEmpty(q)) {
        printf("\nQueue is empty\n");
        return;
    }

    printf("\nCurrent Planet Positions:\n");
    int i = q->front;
    while (1) {
        printf("Planet: %-10s  Zodiac: %s\n",
               q->data[i].name,
               zodiac[q->data[i].zodiacIndex]);

        if (i == q->rear)
            break;
        i = (i + 1) % SIZE;
    }
}

// Simulate 1 step of movement
void simulateStep(Queue *q, const char *zodiac[]) {
    if (isEmpty(q)) return;

    int count = (q->rear >= q->front) ? 
                (q->rear - q->front + 1) : 
                (SIZE - q->front + q->rear + 1);

    printf("\n--- Simulating Movement ---\n");
    for (int i = 0; i < count; i++) {
        Planet p = dequeue(q);
        p.zodiacIndex = (p.zodiacIndex + 1) % MAX;  // Move forward
        enqueue(q, p);
    }

    display(q, zodiac);
}

int main() {
    const char *zodiac[12] = {
        "Aries", "Taurus", "Gemini", "Cancer",
        "Leo", "Virgo", "Libra", "Scorpio",
        "Sagittarius", "Capricorn", "Aquarius", "Pisces"
    };

    Queue q;
    initQueue(&q);

    int choice;
    while (1) {
        printf("\n--- Planet Zodiac Simulation ---\n");
        printf("1. Add Planet\n");
        printf("2. Display Planet Positions\n");
        printf("3. Simulate Movement Step\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Planet p;
            printf("Enter planet name: ");
            scanf("%s", p.name);
            printf("Enter starting zodiac index (0-11): ");
            scanf("%d", &p.zodiacIndex);
            enqueue(&q, p);
        }

        else if (choice == 2) {
            display(&q, zodiac);
        }

        else if (choice == 3) {
            simulateStep(&q, zodiac);
        }

        else if (choice == 4) {
            break;
        }

        else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}

// A program that:
//  -Uses efficient data structures to compute numerology -numbers for names.
// -Stores and organises results in a structured way. -Analyses frequency and patterns in numerology 
// data