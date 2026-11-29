-- local inspect = require("inspect")
require("BigNum")

if #arg < 1 then
	print("Pass input file as arg1")
end

io.input(arg[1])

local test_run = 1

local num_cards = 119315717514047
local repcount = 101741582076661

Lines = {}
-- read the lines in table 'lines'
for line in io.lines() do
	table.insert(Lines, line)
end
local results = {}

-- This sort of operation always results in a form like a*x+b where x is the base number, a and b come form the input
-- b can be calculated if we set x to 0
-- a can be calculated if we set x to 1 and subtract b from the result
local iterate_testnum = function(n, num_cards)
	for _, line in pairs(Lines) do
		local _, to = string.find(line, "deal into new stack")
		if to ~= nil then
			n = num_cards - 1 - n
		end
		_, to = string.find(line, "cut")
		if to ~= nil then
			local val = tonumber(string.sub(line, to + 1, -1))
			n = n - val
		end
		_, to = string.find(line, "deal with increment")
		if to ~= nil then
			local val = tonumber(string.sub(line, to + 1, -1))
			n = n * val
		end
		n = n % num_cards
	end
	return n % num_cards
end

if test_run then
	print("Test single iteration of 2019, expected output is 8191")
	print(iterate_testnum(2019, 10007), "\n\n")
end


-- Repeatedly applying the a(ax+b)+b etc pattern results in the following form:
-- a^n*x + a^(n-1)*b + a^(n-2)*b .... b
-- That is a^n*x + a geometric sequence with q=a and a0=b

local zero = BigNum.new(0)
local one = BigNum.new(1)
-- return x^n mod m
modexp = function(x, n, m)
	x = BigNum.new(x)
	n = BigNum.new(n)
	m = BigNum.new(m)
	-- print(x, n, m)
	if n == zero then
		-- print("Base case")
		return 1
	end
	local is_odd = n % 2
	local x2 = (x * x) % m
	if is_odd == zero then
		return modexp(x2, n / 2, m)
	else
		local y = x * modexp(x2, (n - 1) / 2, m)
		y = y % m
		return y
	end
end

if test_run then
	print("Test modular exponentiation, expected output is 24")
	print(modexp(2, 10, 1000), "\n\n")
end

-- for multiplicative inverse a should be the modulo and
-- b should be the number whose inverse we are looking for
local exteuclid = function(a, b)
	local a = BigNum.new(a)
	local b = BigNum.new(b)
	local s0, s1 = one, zero
	local r0, r1 = a, b
	while r1 ~= zero do
		local qi = r0 / r1
		r0, r1 = r1, r0 - qi * r1
		s0, s1 = s1, s0 - qi * s1
	end
	return s0
end

if test_run then
	print("Test extended euclid, expected output is 32")
	print(exteuclid(20, 71), "\n\n")
end

local mult_mod_inverse = function(a, m)
	a = BigNum.new(a)
	m = BigNum.new(m)
	local ret = exteuclid(a, m)
	ret = (ret + m) % m
	return ret
end

if test_run then
	print("Test modular inverse, expected output is 12")
	print(mult_mod_inverse(10, 17), "\n\n")
end



-- we are looking for x, a number where the above sequence applied n times results in 2020
-- with the geometric sequence formula we can write
-- $\frac{a^{n-1}-1}{a-1}\cdot b + a^n \cdot x = 2020$
-- we can rearrange that to $x = (2020 - \sum_{i=0}^{n-1}a^i \cdot b) \cdot (a^n)^{-1}$

-- n means n elements, so the last term is a^(n-1)
function geosum(a, n, m)
	a = BigNum.new(a)
	n = BigNum.new(n)
	m = BigNum.new(m)
	if n == zero then return 1 end
	if n == BigNum.new(2) then return (1 + a) % m end
	local a2 = (a * a) % m
	local an1 = modexp(a, n - 1, m)
	if n % 2 == one then
		return (an1 + (1 + a) * geosum(a2, (n - 1) / 2, m)) % m
	else
		return ((1 + a) * geosum(a2, n / 2, m)) % m
	end
end

if test_run then
	print("Test geometric sum, expected output is 11")
	print(geosum(10, 4, 100), "\n\n")
end

local get_card_at_pos = function(pos, repcount, num_cards)
	local b = BigNum.new(iterate_testnum(0, num_cards))
	local a = BigNum.new(iterate_testnum(1, num_cards) - b)
	local n = BigNum.new(repcount)
	local m = BigNum.new(num_cards)

	local an = modexp(a, n, m)
	local an_inv = mult_mod_inverse(an, m)
	local s = geosum(a, n, m)
	local x = an_inv * (pos - s * b)
	return x % num_cards
end

pos = 2019
pos = iterate_testnum(pos, 10007)
print(pos)
print(get_card_at_pos(pos, 1, 10007))
