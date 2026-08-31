#Employee payroll and reporting tool
#Group Members: Mikai Blake (2409636), Justin Coleman (2408176), John-Paul Bailey (), & Javon Williams (2404391)

import csv
import os
from datetime import datetime

class Employee:
    #represents an employee with all their information
    
    def __init__(self, empID, firstName, lastName, role, status):
        self.id = int(empID)
        self.firstName = firstName
        self.lastName = lastName
        self.role = role
        self.status = status.lower()
        
    def fullName(self):
        return f"{self.firstName} {self.lastName}"

def displayMenu():
    #display the main menu
    print("\n========================================")
    print("PAYROLL MANAGEMENT SYSTEM")
    print("========================================\n")
    print("1. Load Employees")
    print("2. View Employee List (Filter by Status)")
    print("3. Calculate Payroll for All Eligible Employees")
    print("4. View Payroll Summary Report")
    print("5. Exit")
    print("========================================")
    
def loadEmployees():
    #load employees from employee.csv
    
    if not os.path.exists("employee.csv"):
        print("\nError: employee.csv file not found!")
        print("Please run the C program first to create employee records.")
        return []
    
    employees = []
    
    try:
        with open("employee.csv", "r") as file:
            reader = csv.reader(file)
            
            for row in reader:
                if not row or len(row) < 5:
                    continue
                
                emp = Employee(
                    empID=row[0].strip(),
                    firstName=row[1].strip(),
                    lastName=row[2].strip(),
                    role=row[3].strip(),
                    status=row[4].strip()
                )
                employees.append(emp)
                
            if len(employees) == 0:
                print("\n  No employee records found.")
            else:
                print(f"\n Successfully loaded {len(employees)} employees!")
                
                activeCount = sum(1 for e in employees if e.status == "active")
                onLeaveCount = sum(1 for e in employees if e.status == "on leave")
                terminatedCount = sum(1 for e in employees if e.status == "terminated")
                
                print(f"   Active: {activeCount}")
                print(f"   On Leave: {onLeaveCount}")
                print(f"   Terminated: {terminatedCount}")
                
            return employees
        
    except Exception as e:
        print(f"\n Error reading file: {e}")
        return []
        
def getLastPayslip(employeeID):
    #retrieve the last payslip information
    
    if not os.path.exists("payroll.csv"):
        return None
    
    try:
        with open("payroll.csv", "r") as file:
            reader = csv.DictReader(file)
            employeeRecords = []
            
            for row in reader:
                if int(row["employeeID"]) == employeeID:
                    employeeRecords.append(row)
                    
            if employeeRecords:
                return employeeRecords[-1]
            
    except Exception:
        pass
    
    return None

def viewEmployees(employees):
    #display all employees with payslip information
    
    if not employees:
        print("\n No employees loaded. Please select option 1 first.")
        return
    
    print("\nFilter by Status: ")
    print("1. Show All")
    print("2. Show Active Only")
    print("3. Show On Leave Only")
    print("4. Show Terminated Only")
    
    filterChoice = input("Enter choice (1-4): ")
    
    if filterChoice == '1':
        filteredEmployees = employees
    elif filterChoice == '2':
        filteredEmployees = [e for e in employees if e.status == "active"]
    elif filterChoice == '3':
        filteredEmployees = [e for e in employees if e.status == "on leave"]
    elif filterChoice == '4':
        filteredEmployees = [e for e in employees if e.status == "terminated"]
    else:
        print("Invalid choice. Showing all employees.")
        filteredEmployees = employees
        
    if not filteredEmployees:
        print("\nNo employees match the selected filter")
        return
    
    print("\n" + "="*120)
    print(f"{'ID':<6} {'Name':<20} {'Role':<20} {'Status':<12} Last Payslip Info")
    print("="*120)
    
    for emp in filteredEmployees:
        payslip = getLastPayslip(emp.id)
        
        if payslip:
            payslipInfo = (f"Paid: {payslip['date'][:10]} |"
                           f"Net: ${float(payslip['netPay']):.2f}")
        else:
            payslipInfo = "No payroll history"
            
        print(f"{emp.id:<6} {emp.fullName():<20} {emp.role:<20} "
              f"{emp.status:<12} {payslipInfo}")
        
    print("="*120)

def savePayrollRecords(records):
    """Save payroll records to payroll.csv"""
    
    file_exists = os.path.exists("payroll.csv")
    
    with open("payroll.csv", "a", newline='') as file:
        writer = csv.DictWriter(file, fieldnames=[
            'date', 'employeeID', 'employeeName', 'hoursWorked', 
            'hourlyRate', 'grossPay', 'nisDeduction', 
            'educationTax', 'netPay'
        ])
        
        if not file_exists:
            writer.writeheader()
        
        writer.writerows(records)

def calculatePayroll(employees):
    """Process payroll for all active employees"""
    
    if not employees:
        print("\n No employees loaded. Please select option 1 first.")
        return
    
    activeEmployees = [e for e in employees if e.status == "active"]
    
    if not activeEmployees:
        print("\n No active employees found for payroll processing.")
        return
    
    print(f"\n📊 Processing payroll for {len(activeEmployees)} active employee(s)...")
    print("-" * 50)
    
    payrollRecords = []
    
    for emp in activeEmployees:
        print(f"\n👤 Employee: {emp.fullName()} (ID: {emp.id})")
        print(f"   Role: {emp.role}")
        
        while True:
            try:
                hours = float(input("   Hours worked this period: "))
                if hours < 0:
                    print("   Hours cannot be negative.")
                    continue
                break
            except ValueError:
                print("   Invalid input. Please enter a number.")
        
        while True:
            try:
                rate = float(input("   Hourly rate ($): "))
                if rate < 0:
                    print("   Rate cannot be negative.")
                    continue
                break
            except ValueError:
                print("   Invalid input. Please enter a number.")
        
        grossPay = hours * rate
        nis = grossPay * 0.025
        afterNis = grossPay - nis
        educationTax = afterNis * 0.0225
        netPay = grossPay - nis - educationTax
        
        record = {
            'date': datetime.now().strftime("%Y-%m-%d %H:%M:%S"),
            'employeeID': emp.id,
            'employeeName': emp.fullName(),
            'hoursWorked': hours,
            'hourlyRate': rate,
            'grossPay': round(grossPay, 2),
            'nisDeduction': round(nis, 2),
            'educationTax': round(educationTax, 2),
            'netPay': round(netPay, 2)
        }
        
        payrollRecords.append(record)
        
        print(f"\n   Summary for {emp.fullName()}:")
        print(f"      Gross: ${grossPay:.2f} | NIS: ${nis:.2f} | Ed Tax: ${educationTax:.2f} | Net: ${netPay:.2f}")
    
    if payrollRecords:
        savePayrollRecords(payrollRecords)
        print(f"\nPayroll completed! Processed {len(payrollRecords)} employee(s)")
        print(f"   Total payroll amount: ${sum(r['netPay'] for r in payrollRecords):.2f}")

def viewPayrollSummary():
    """Display payroll summary reports"""
    
    if not os.path.exists("payroll.csv"):
        print("\nNo payroll history found. Please run payroll calculation first.")
        return
    
    payrollData = []
    
    with open("payroll.csv", "r") as file:
        reader = csv.DictReader(file)
        for row in reader:
            row['grossPay'] = float(row['grossPay'])
            row['nisDeduction'] = float(row['nisDeduction'])
            row['educationTax'] = float(row['educationTax'])
            row['netPay'] = float(row['netPay'])
            payrollData.append(row)
    
    if not payrollData:
        print("\nNo payroll records found.")
        return
    
    totalNetPay = sum(r['netPay'] for r in payrollData)
    totalNis = sum(r['nisDeduction'] for r in payrollData)
    totalEdTax = sum(r['educationTax'] for r in payrollData)
    
    print("\n" + "="*60)
    print("            PAYROLL SUMMARY REPORT")
    print("="*60)
    
    print(f"\nOVERALL TOTALS:")
    print(f"   Total Net Pay: ${totalNetPay:,.2f}")
    print(f"   Total NIS Deductions: ${totalNis:,.2f}")
    print(f"   Total Education Tax: ${totalEdTax:,.2f}")
    print(f"   Total Deductions: ${totalNis + totalEdTax:,.2f}")
    

def main():
    #main program loop
    employees = [] #will store loaded employees
    
    while True:
        displayMenu()
        choice = input("Enter your choice (1-5): ")
        
        if choice == '1':
            employees = loadEmployees()
        elif choice == '2':
            viewEmployees(employees)
        elif choice == '3':
            calculatePayroll(employees)
        elif choice == '4':
            viewPayrollSummary()
        elif choice == '5':
            print("Exiting...")
            break
        else:
            print("Invalid choice. Please try again.")
            
            
            
if __name__ == "__main__":
    print("\n" + "="*50)
    print("EMPLOYEE PAYROLL MANAGEMENT SYSTEM")
    print("Python Payroll and Reporting Tool")
    print("="*50)
    main()
    
    