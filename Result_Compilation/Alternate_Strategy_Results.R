library(ggplot2)
library(dplyr)
library(readr)

# Load and preprocess data for each sport
football_data <- read_csv("Football_Season_Data.csv") %>%
  mutate(SPORT = "Football") %>%
  mutate(DATE = as.Date(DATES, format = "%m/%d/%Y"),
      SELECT_OUTCOME = as.numeric(SELECT_OUTCOME))

basketball_data <- read_csv("Basketball_Season_Data.csv") %>%
  mutate(SPORT = "Basketball") %>%
  mutate(DATE = as.Date(DATES, format = "%m/%d/%Y"),
      SELECT_OUTCOME = as.numeric(SELECT_OUTCOME))

hockey_data <- read_csv("Hockey_Season_Data.csv") %>%
  mutate(SPORT = "Hockey") %>%
  mutate(DATE = as.Date(DATES, format = "%m/%d/%Y"),
      SELECT_OUTCOME = as.numeric(SELECT_OUTCOME))

soccer_data <- read_csv("Soccer_Season_Data.csv") %>%
  mutate(SPORT = "Soccer") %>%
  mutate(DATE = as.Date(DATES, format = "%m/%d/%Y"),
      SELECT_OUTCOME = as.numeric(SELECT_OUTCOME))


# Combine all sports data into one dataframe
all_sports_data <- bind_rows(football_data, basketball_data, hockey_data, soccer_data)

# Calculate cumulative values by date for all sports combined
cumulative_data <- all_sports_data %>%
  group_by(DATE) %>%
  summarise(TOTAL_CUMULATIVE_PLUS_MINUS = sum(SELECT_OUTCOME, na.rm = TRUE)) %>%
  mutate(CUMULATIVE_PLUS_MINUS = cumsum(TOTAL_CUMULATIVE_PLUS_MINUS))


# Calculate cumulative values by date for each sport
cumulative_by_sport <- all_sports_data %>%
  group_by(SPORT, DATE) %>%
  summarise(DAILY_TOTAL = sum(SELECT_OUTCOME, na.rm = TRUE),.groups = 'drop') %>%
  group_by(SPORT) %>%
  arrange(DATE) %>%
  mutate(SPORT_CUMULATIVE = cumsum(DAILY_TOTAL)) %>% ungroup()


# Plotting the combined data with lines for each sport and total
p_combined <- ggplot() +
  geom_line(data = cumulative_by_sport, 
      aes(x = DATE, y = SPORT_CUMULATIVE, color = SPORT), size = 0.8) +  
  geom_line(data = cumulative_data, 
      aes(x = DATE, y = CUMULATIVE_PLUS_MINUS, color = "All Sports"), size = 1.0) +  
  labs(title = "Return Analysis: All Sports Combined and Individual Sports",
      x = "Date", y = "Return", color = "Sport") +
  theme_minimal() +
  theme(legend.title = element_blank(), 
        legend.position = "top") +
  scale_color_manual(values = c("Football" = "coral", "Basketball" = "orange", 
        "Hockey" = "lightblue", "Soccer" = "lightgreen", "All Sports" = "darkgrey"))
print(p_combined)