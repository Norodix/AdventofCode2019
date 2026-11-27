-- local inspect = require("inspect")

if #arg < 1 then
	print("Pass input file as arg1")
end

io.input(arg[1])

local testnum = 2019
local num_cards = 10007

for line in io.lines() do
	local _, to = string.find(line, "deal into new stack")
	if to ~= nil then
		testnum = num_cards - 1 - testnum
	end
	_, to = string.find(line, "cut")
	if to ~= nil then
		local val = tonumber(string.sub(line, to + 1, -1))
		testnum = testnum - val
	end
	_, to = string.find(line, "deal with increment")
	if to ~= nil then
		local val = tonumber(string.sub(line, to + 1, -1))
		testnum = testnum * val
	end
	testnum = testnum % num_cards
end

print(testnum)
