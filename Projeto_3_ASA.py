from pulp import *


#Projeto_3_ASA


# Function to retrive the input data
def parseData():
    nr_types_toys, nr_packages, max_capacity = map(int, input().split())

    nr_total_toys = 0
    nr_total_packages = 0
    mult_toys = 0
    mult_pack = 0

    toys_dict = {}
    toys_vars = {}

    # The dict key is the toy number and the value is the toy object
    for i in range(1, nr_types_toys + 1):
        profit, capacity = map(int, input().split())
        toys_dict[i] = {'cap': capacity, 'pac': 0}
        # Variable : toy quantity
        toys_vars[i] = LpVariable(f"x{i}", lowBound=0, upBound=capacity , cat='Integer')
        # Sum of total number of toys
        nr_total_toys += toys_vars[i]
        # Factor between the toy quantity and its profit
        mult_toys += toys_vars[i] * profit
    

    for package in range(1, nr_packages + 1):
        i, j, k, profit = map(int, input().split())
        min_cap = min(toys_dict[i]['cap'], toys_dict[j]['cap'], toys_dict[k]['cap'])
        # Variable : package quantity
        package_var = LpVariable(f"p{package}", lowBound=0, upBound=min_cap, cat='Integer')
        # Sum of total number of packages
        nr_total_packages += package_var
        # Factor between the package quantity and its profit
        mult_pack += package_var * profit
        #Adding the package quantity in 'pac' of toys_dict of each toy that is included in the package
        toys_dict[i]['pac'] += package_var
        toys_dict[j]['pac'] += package_var
        toys_dict[k]['pac'] += package_var

    return nr_types_toys, nr_packages, max_capacity, toys_dict, toys_vars, \
           nr_total_toys, nr_total_packages, mult_toys, mult_pack



# Retrives the input data
nr_types_toys, nr_packages, max_capacity, toys_dict, toys_vars, \
nr_total_toys, nr_total_packages, mult_toys, mult_pack  = parseData()

# Creates a new LP problem
prob = LpProblem("Toys_production", LpMaximize)

# Objective
prob += mult_toys + mult_pack

# Constraints
prob += nr_total_toys + 3 * nr_total_packages <= max_capacity

for nr_toy, toy in toys_dict.items():
    #If the toy is in any packages
    if toy['pac']:
        prob += toy['pac'] + toys_vars[nr_toy] <= toy['cap']        

# Resolution
prob.solve(GLPK(msg=0))

# Prints the value of the objective
print(int(value(prob.objective)))
