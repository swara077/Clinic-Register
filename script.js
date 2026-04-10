// Clinic Register - Hospital Patient & Visit Tracker
// JavaScript implementation

class Visit {
    constructor(patientID, date, diagnosis, prescription) {
        this.patientID = patientID;
        this.date = date;
        this.diagnosis = diagnosis;
        this.prescription = prescription || 'None';
    }

    display() {
        return `
            <div class="visit-card">
                <h4>Visit Details</h4>
                <p><strong>📅 Date:</strong> ${this.date}</p>
                <p><strong>🔍 Diagnosis:</strong> ${this.diagnosis}</p>
                <p><strong>💊 Prescription:</strong> ${this.prescription}</p>
            </div>
        `;
    }

    toJSON() {
        return {
            patientID: this.patientID,
            date: this.date,
            diagnosis: this.diagnosis,
            prescription: this.prescription
        };
    }

    static fromJSON(obj) {
        return new Visit(obj.patientID, obj.date, obj.diagnosis, obj.prescription);
    }
}

class Patient {
    constructor(id, name, age, phone) {
        this.patientID = id;
        this.name = name;
        this.age = age;
        this.phone = phone;
    }

    display() {
        return `
            <div class="visit-card">
                <h4>👤 Patient Information</h4>
                <p><strong>ID:</strong> ${this.patientID}</p>
                <p><strong>Name:</strong> ${this.name}</p>
                <p><strong>Age:</strong> ${this.age}</p>
                <p><strong>Phone:</strong> ${this.phone}</p>
            </div>
        `;
    }

    toJSON() {
        return {
            patientID: this.patientID,
            name: this.name,
            age: this.age,
            phone: this.phone
        };
    }

    static fromJSON(obj) {
        return new Patient(obj.patientID, obj.name, obj.age, obj.phone);
    }
}

class HospitalSystem {
    constructor() {
        this.patients = this.loadPatients();
        this.visits = this.loadVisits();
    }

    savePatients() {
        localStorage.setItem('patients', JSON.stringify(this.patients.map(p => p.toJSON())));
    }

    saveVisits() {
        localStorage.setItem('visits', JSON.stringify(this.visits.map(v => v.toJSON())));
    }

    loadPatients() {
        const data = localStorage.getItem('patients');
        return data ? JSON.parse(data).map(obj => Patient.fromJSON(obj)) : [];
    }

    loadVisits() {
        const data = localStorage.getItem('visits');
        return data ? JSON.parse(data).map(obj => Visit.fromJSON(obj)) : [];
    }

    patientExists(id) {
        return this.patients.some(p => p.patientID === id);
    }

    findPatient(id) {
        return this.patients.find(p => p.patientID === id);
    }

    registerPatient(id, name, age, phone) {
        if (this.patientExists(id)) {
            return { success: false, message: `❌ Patient ID '${id}' already exists!` };
        }
        if (age <= 0 || age > 150) {
            return { success: false, message: '❌ Invalid age entered.' };
        }
        if (phone.length < 7) {
            return { success: false, message: '❌ Phone number too short.' };
        }

        const patient = new Patient(id, name, age, phone);
        this.patients.push(patient);
        this.savePatients();
        return { success: true, message: '✅ Patient registered successfully!' };
    }

    addVisit(patientID, date, diagnosis, prescription) {
        if (!this.patientExists(patientID)) {
            return { success: false, message: `❌ No patient found with ID '${patientID}'.` };
        }

        const visit = new Visit(patientID, date, diagnosis, prescription);
        this.visits.push(visit);
        this.saveVisits();
        return { success: true, message: '✅ Visit record added!' };
    }

    searchPatient(id) {
        const patient = this.findPatient(id);
        if (!patient) {
            return { success: false, message: '❌ Patient not found.' };
        }

        const patientVisits = this.visits.filter(v => v.patientID === id);
        return {
            success: true,
            patient: patient,
            visits: patientVisits
        };
    }

    getAllPatients() {
        return this.patients;
    }

    getFrequentVisitors(minVisits) {
        const visitCount = {};
        this.visits.forEach(v => {
            visitCount[v.patientID] = (visitCount[v.patientID] || 0) + 1;
        });

        return this.patients.filter(p => (visitCount[p.patientID] || 0) > minVisits)
                           .map(p => ({
                               patient: p,
                               visits: visitCount[p.patientID] || 0
                           }));
    }

    getMonthlyVisits() {
        const now = new Date();
        const currentMonth = `${now.getFullYear()}-${String(now.getMonth() + 1).padStart(2, '0')}`;
        const count = this.visits.filter(v => v.date.startsWith(currentMonth)).length;
        return { month: currentMonth, count: count };
    }
}

// Initialize the system
const system = new HospitalSystem();

// DOM manipulation functions
function showSection(sectionId) {
    document.querySelectorAll('.section').forEach(section => {
        section.classList.remove('active');
    });
    if (sectionId) {
        document.getElementById(sectionId).classList.add('active');
    }
}

function showMessage(elementId, message, isSuccess) {
    const element = document.getElementById(elementId);
    element.innerHTML = `<div class="message ${isSuccess ? 'success' : 'error'}">${message}</div>`;
    setTimeout(() => element.innerHTML = '', 5000);
}

// Event listeners
document.getElementById('registerForm').addEventListener('submit', function(e) {
    e.preventDefault();
    const id = document.getElementById('patientID').value;
    const name = document.getElementById('name').value;
    const age = parseInt(document.getElementById('age').value);
    const phone = document.getElementById('phone').value;

    const result = system.registerPatient(id, name, age, phone);
    showMessage('registerMessage', result.message, result.success);
    if (result.success) {
        this.reset();
        updatePatientsTable();
    }
});

document.getElementById('visitForm').addEventListener('submit', function(e) {
    e.preventDefault();
    const patientID = document.getElementById('visitPatientID').value;
    const date = document.getElementById('date').value;
    const diagnosis = document.getElementById('diagnosis').value;
    const prescription = document.getElementById('prescription').value;

    const result = system.addVisit(patientID, date, diagnosis, prescription);
    showMessage('visitMessage', result.message, result.success);
    if (result.success) {
        this.reset();
        // Set default date to today again
        document.getElementById('date').valueAsDate = new Date();
    }
});

document.getElementById('searchForm').addEventListener('submit', function(e) {
    e.preventDefault();
    const id = document.getElementById('searchID').value;
    const result = system.searchPatient(id);

    const searchResult = document.getElementById('searchResult');
    if (!result.success) {
        searchResult.innerHTML = `<div class="message error">${result.message}</div>`;
    } else {
        let html = result.patient.display();
        html += `<h3>📋 Visit History (${result.visits.length} visit(s))</h3>`;
        if (result.visits.length === 0) {
            html += '<p>No visits recorded yet.</p>';
        } else {
            result.visits.forEach((visit, index) => {
                html += `<h4>Visit #${index + 1}</h4>${visit.display()}`;
            });
        }
        searchResult.innerHTML = html;
    }
});

document.getElementById('frequentForm').addEventListener('submit', function(e) {
    e.preventDefault();
    const threshold = parseInt(document.getElementById('visitThreshold').value);
    const frequent = system.getFrequentVisitors(threshold);

    const tbody = document.querySelector('#frequentTable tbody');
    tbody.innerHTML = '';
    if (frequent.length === 0) {
        tbody.innerHTML = '<tr><td colspan="3" style="text-align: center;">No patients found with the specified number of visits.</td></tr>';
    } else {
        frequent.forEach(item => {
            const row = tbody.insertRow();
            row.insertCell(0).textContent = item.patient.patientID;
            row.insertCell(1).textContent = item.patient.name;
            row.insertCell(2).textContent = item.visits;
        });
    }
});

function updatePatientsTable() {
    const tbody = document.querySelector('#patientsTable tbody');
    tbody.innerHTML = '';
    const patients = system.getAllPatients();
    if (patients.length === 0) {
        tbody.innerHTML = '<tr><td colspan="4" style="text-align: center;">No patients registered yet.</td></tr>';
    } else {
        patients.forEach(patient => {
            const row = tbody.insertRow();
            row.insertCell(0).textContent = patient.patientID;
            row.insertCell(1).textContent = patient.name;
            row.insertCell(2).textContent = patient.age;
            row.insertCell(3).textContent = patient.phone;
        });
    }
}

function updateMonthlyReport() {
    const result = system.getMonthlyVisits();
    document.getElementById('monthlyResult').innerHTML = `
        <p><strong>📅 Current Month:</strong> ${result.month}</p>
        <p><strong>🏥 Total Visits:</strong> ${result.count}</p>
    `;
}

// Initialize tables and reports
updatePatientsTable();
updateMonthlyReport();

// Set default date to today
document.getElementById('date').valueAsDate = new Date();