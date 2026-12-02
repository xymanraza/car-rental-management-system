
// VELORA - Car Rental Management System
// This version saves information in the browser.
// It is not connected to the C++ backend yet.

const savedData = JSON.parse(localStorage.getItem("veloraData") || "null");

let cars = savedData?.cars || [
    { id: "C101", brand: "Toyota", model: "Corolla", year: 2023, rate: 6500, status: "Available" },
    { id: "C102", brand: "Honda", model: "Civic", year: 2024, rate: 8500, status: "Rented" },
    { id: "C103", brand: "Suzuki", model: "Swift", year: 2022, rate: 4800, status: "Available" }
];

let rentals = savedData?.rentals || [
    {
        id: "R1001",
        customer: "Ahmed Khan",
        carId: "C102",
        carName: "Honda Civic",
        date: new Date().toISOString().slice(0, 10),
        days: 3,
        total: 25500,
        status: "Active"
    }
];

function saveData() {
    localStorage.setItem("veloraData", JSON.stringify({ cars, rentals }));
}

function money(amount) {
    return "Rs. " + Number(amount).toLocaleString("en-PK");
}

function safe(value) {
    return String(value).replace(/[&<>"']/g, char => ({
        "&": "&amp;",
        "<": "&lt;",
        ">": "&gt;",
        '"': "&quot;",
        "'": "&#039;"
    })[char]);
}

function notify(message) {
    const toast = document.getElementById("toast");
    toast.textContent = message;
    toast.classList.add("show");

    clearTimeout(notify.timer);
    notify.timer = setTimeout(() => {
        toast.classList.remove("show");
    }, 2500);
}

// ---------------- PAGE NAVIGATION ----------------

function openPage(pageName) {
    document.querySelectorAll(".page").forEach(page => {
        page.classList.remove("active");
    });

    document.querySelectorAll(".nav").forEach(button => {
        button.classList.toggle("active", button.dataset.page === pageName);
    });

    document.getElementById(pageName).classList.add("active");

    const titles = {
        dashboard: "Dashboard",
        cars: "Manage Cars",
        rentals: "Rentals",
        history: "Rental History"
    };

    document.getElementById("page-title").textContent = titles[pageName];
    renderAll();
}

document.querySelectorAll(".nav").forEach(button => {
    button.addEventListener("click", () => {
        openPage(button.dataset.page);
    });
});

document.querySelectorAll("[data-open-page]").forEach(button => {
    button.addEventListener("click", () => {
        openPage(button.dataset.openPage);
    });
});

// ---------------- MODAL FUNCTIONS ----------------

function showModal(id) {
    document.getElementById(id).classList.remove("hidden");
}

function hideModal(id) {
    document.getElementById(id).classList.add("hidden");
}

document.querySelectorAll("[data-close]").forEach(button => {
    button.addEventListener("click", () => {
        hideModal(button.dataset.close);
    });
});

// ---------------- DASHBOARD ----------------

function renderDashboard() {
    const available = cars.filter(car => car.status === "Available").length;
    const rented = cars.filter(car => car.status === "Rented").length;

    document.getElementById("total-cars").textContent = cars.length;
    document.getElementById("available-cars").textContent = available;
    document.getElementById("rented-cars").textContent = rented;
    document.getElementById("total-rentals").textContent = rentals.length;

    const recent = [...rentals].reverse().slice(0, 5);

    document.getElementById("recent-table").innerHTML =
        recent.length ? recent.map(rental => `
            <tr>
                <td>${safe(rental.customer)}</td>
                <td>${safe(rental.carName)}</td>
                <td>${safe(rental.date)}</td>
                <td><span class="status ${rental.status === "Active" ? "active-status" : "returned"}">${rental.status}</span></td>
            </tr>
        `).join("") :
        `<tr><td colspan="4">No rentals yet.</td></tr>`;
}

// ---------------- CAR MANAGEMENT ----------------

function renderCars() {
    const search = document.getElementById("car-search").value.toLowerCase();
    const filter = document.getElementById("car-filter").value;

    const filteredCars = cars.filter(car => {
        const matchesSearch =
            `${car.id} ${car.brand} ${car.model} ${car.year}`
            .toLowerCase().includes(search);

        const matchesFilter = filter === "all" || car.status === filter;

        return matchesSearch && matchesFilter;
    });

    document.getElementById("cars-table").innerHTML =
        filteredCars.map(car => `
            <tr>
                <td><strong>${safe(car.id)}</strong></td>
                <td>${safe(car.brand)} ${safe(car.model)}</td>
                <td>${car.year}</td>
                <td>${money(car.rate)}</td>
                <td>
                    <span class="status ${car.status.toLowerCase()}">
                        ${car.status}
                    </span>
                </td>
                <td>
                    <button class="action-button" onclick="editCar('${safe(car.id)}')">Edit</button>
                    <button class="action-button delete" onclick="deleteCar('${safe(car.id)}')">Delete</button>
                </td>
            </tr>
        `).join("");

    document.getElementById("cars-empty").classList.toggle("hidden", filteredCars.length > 0);
}

document.getElementById("add-car-btn").addEventListener("click", () => {
    document.getElementById("car-form").reset();
    document.getElementById("car-form-title").textContent = "Add a car";
    document.getElementById("edit-id").value = "";
    document.getElementById("car-id").disabled = false;
    document.getElementById("car-error").textContent = "";
    showModal("car-modal");
});

function editCar(id) {
    const car = cars.find(item => item.id === id);
    if (!car) return;

    document.getElementById("car-form-title").textContent = "Edit car";
    document.getElementById("edit-id").value = car.id;
    document.getElementById("car-id").value = car.id;
    document.getElementById("car-id").disabled = true;
    document.getElementById("car-brand").value = car.brand;
    document.getElementById("car-model").value = car.model;
    document.getElementById("car-year").value = car.year;
    document.getElementById("car-rate").value = car.rate;
    document.getElementById("car-error").textContent = "";

    showModal("car-modal");
}

function deleteCar(id) {
    const car = cars.find(item => item.id === id);
    if (!car) return;

    if (car.status === "Rented") {
        notify("Return this car before deleting it.");
        return;
    }

    if (!confirm("Are you sure you want to delete this car?")) return;

    cars = cars.filter(item => item.id !== id);
    saveData();
    renderAll();
    notify("Car deleted successfully.");
}

document.getElementById("car-form").addEventListener("submit", event => {
    event.preventDefault();

    const oldId = document.getElementById("edit-id").value;
    const id = document.getElementById("car-id").value.trim().toUpperCase();
    const brand = document.getElementById("car-brand").value.trim();
    const model = document.getElementById("car-model").value.trim();
    const year = Number(document.getElementById("car-year").value);
    const rate = Number(document.getElementById("car-rate").value);
    const error = document.getElementById("car-error");

    if (!id || !brand || !model) {
        error.textContent = "Please fill in all the fields.";
        return;
    }

    if (!oldId && cars.some(car => car.id.toLowerCase() === id.toLowerCase())) {
        error.textContent = "This car ID already exists.";
        return;
    }

    if (!Number.isInteger(year) || year < 1980 || year > 2035 || rate <= 0) {
        error.textContent = "Enter a valid year and daily rate.";
        return;
    }

    if (oldId) {
        const car = cars.find(item => item.id === oldId);
        Object.assign(car, { brand, model, year, rate });
    } else {
        cars.push({
            id,
            brand,
            model,
            year,
            rate,
            status: "Available"
        });
    }

    saveData();
    hideModal("car-modal");
    renderAll();
    notify(oldId ? "Car updated successfully." : "Car added successfully.");
});

// ---------------- RENTAL MANAGEMENT ----------------

function openRentalForm() {
    const availableCars = cars.filter(car => car.status === "Available");

    if (availableCars.length === 0) {
        notify("There are no available cars.");
        return;
    }

    document.getElementById("rental-form").reset();

    document.getElementById("rental-car").innerHTML =
        availableCars.map(car => `
            <option value="${safe(car.id)}">
                ${safe(car.id)} - ${safe(car.brand)} ${safe(car.model)} (${money(car.rate)}/day)
            </option>
        `).join("");

    document.getElementById("rental-date").value =
        new Date().toISOString().slice(0, 10);

    document.getElementById("rental-error").textContent = "";

    calculateTotal();
    showModal("rental-modal");
}

document.getElementById("new-rental-btn").addEventListener("click", openRentalForm);

function calculateTotal() {
    const carId = document.getElementById("rental-car").value;
    const days = Number(document.getElementById("rental-days").value);
    const car = cars.find(item => item.id === carId);

    const total = car && days > 0 ? car.rate * days : 0;

    document.getElementById("rental-total").textContent = money(total);
}

document.getElementById("rental-car").addEventListener("change", calculateTotal);
document.getElementById("rental-days").addEventListener("input", calculateTotal);

document.getElementById("rental-form").addEventListener("submit", event => {
    event.preventDefault();

    const customer = document.getElementById("customer-name").value.trim();
    const carId = document.getElementById("rental-car").value;
    const date = document.getElementById("rental-date").value;
    const days = Number(document.getElementById("rental-days").value);
    const car = cars.find(item => item.id === carId);
    const error = document.getElementById("rental-error");

    if (!customer || !date || !car || !Number.isInteger(days) || days < 1) {
        error.textContent = "Please enter valid rental details.";
        return;
    }

    if (car.status !== "Available") {
        error.textContent = "This car is no longer available.";
        return;
    }

    const nextNumber = rentals.reduce((max, rental) => {
        return Math.max(max, Number(rental.id.replace(/\D/g, "")) || 1000);
    }, 1000) + 1;

    rentals.push({
        id: "R" + nextNumber,
        customer,
        carId,
        carName: car.brand + " " + car.model,
        date,
        days,
        total: car.rate * days,
        status: "Active"
    });

    car.status = "Rented";

    saveData();
    hideModal("rental-modal");
    renderAll();
    notify("Rental created successfully.");
});

// ---------------- RETURN A CAR ----------------

function returnCar(rentalId) {
    const rental = rentals.find(item => item.id === rentalId);

    if (!rental || rental.status !== "Active") return;

    if (!confirm("Confirm that this car has been returned?")) return;

    rental.status = "Returned";

    const car = cars.find(item => item.id === rental.carId);
    if (car) car.status = "Available";

    saveData();
    renderAll();
    notify("Car returned successfully.");
}

// ---------------- RENTAL TABLE ----------------

function renderRentals() {
    const search = document.getElementById("rental-search").value.toLowerCase();
    const filter = document.getElementById("rental-filter").value;

    const filteredRentals = [...rentals].reverse().filter(rental => {
        const matchesSearch =
            `${rental.id} ${rental.customer} ${rental.carName}`
            .toLowerCase().includes(search);

        const matchesFilter = filter === "all" || rental.status === filter;

        return matchesSearch && matchesFilter;
    });

    document.getElementById("rentals-table").innerHTML =
        filteredRentals.map(rental => `
            <tr>
                <td><strong>${safe(rental.id)}</strong></td>
                <td>${safe(rental.customer)}</td>
                <td>${safe(rental.carName)}</td>
                <td>${safe(rental.date)}</td>
                <td>${rental.days}</td>
                <td>${money(rental.total)}</td>
                <td>
                    ${rental.status === "Active"
                        ? `<span class="status active-status">Active</span>
                           <button class="action-button" onclick="returnCar('${safe(rental.id)}')">Return</button>`
                        : `<span class="status returned">Returned</span>`
                    }
                </td>
            </tr>
        `).join("");

    document.getElementById("rentals-empty").classList.toggle("hidden", filteredRentals.length > 0);
}

// ---------------- RENTAL HISTORY ----------------

function renderHistory() {
    document.getElementById("history-table").innerHTML =
        [...rentals].reverse().map(rental => `
            <tr>
                <td><strong>${safe(rental.id)}</strong></td>
                <td>${safe(rental.customer)}</td>
                <td>${safe(rental.carName)}</td>
                <td>${safe(rental.date)}</td>
                <td>${rental.days}</td>
                <td>${money(rental.total)}</td>
                <td>
                    <span class="status ${rental.status === "Active" ? "active-status" : "returned"}">
                        ${rental.status}
                    </span>
                </td>
            </tr>
        `).join("");

    document.getElementById("history-empty").classList.toggle("hidden", rentals.length > 0);
}

// ---------------- SEARCH AND FILTER ----------------

document.getElementById("car-search").addEventListener("input", renderCars);
document.getElementById("car-filter").addEventListener("change", renderCars);

document.getElementById("rental-search").addEventListener("input", renderRentals);
document.getElementById("rental-filter").addEventListener("change", renderRentals);

// ---------------- REFRESH ALL SECTIONS ----------------

function renderAll() {
    renderDashboard();
    renderCars();
    renderRentals();
    renderHistory();
}

saveData();
renderAll();
