library(ggplot2)
library(dplyr)
library(readr)

# Use correct file path
files <- list(
  Football   = "D:/Sports_Prediction_System/Football_Season_Data.csv",
  Basketball = "D:/Sports_Prediction_System/Basketball_Season_Data.csv",
  Hockey     = "D:/Sports_Prediction_System/Hockey_Season_Data.csv",
  Soccer     = "D:/Sports_Prediction_System/Soccer_Season_Data.csv"
)


# Scaling by sports
get_size_scale <- function(sport) {
  switch(sport,
         "Football" = function(value) {
           abs_value <- abs(value)
           if (abs_value <= 3) {
             return(2)
           } else if (abs_value <= 7) {
             return(2.5)
           } else if (abs_value <= 10) {
             return(3)
           } else if (abs_value <= 14) {
             return(3.5)
           } else if (abs_value <= 21) {
             return(4)
           } else {
             return(5)
           }
         },
         "Basketball" = function(value) {
           abs_value <- abs(value)
           if (abs_value <= 3) {
             return(2)
           } else if (abs_value <= 5) {
             return(2.5)
           } else if (abs_value <= 10) {
             return(3)
           } else if (abs_value <= 20) {
             return(3.5)
           } else if (abs_value <= 30) {
             return(4)
           } else {
             return(5)
           }
         },
         function(value) {
           abs_value <- abs(value)
           if (abs_value <= 0.5) {
             return(2)
           } else if (abs_value <= 1) {
             return(2.5)
           } else if (abs_value <= 2) {
             return(3)
           } else if (abs_value <= 3) {
             return(3.5)
           } else if (abs_value <= 4) {
             return(4)
           } else {
             return(5)
           }
         }
  )
}
all_results <- data.frame()


for (sport in names(files)) {
  data <- read_csv(files[[sport]])
  data <- data %>%
    mutate(
        STRATEGY = as.character(STRATEGY),
        SELECT_DIFF = as.numeric(SELECT_DIFF),
        DATE = as.Date(DATES, format = "%m/%d/%Y"),
        SELECT_OUTCOME = as.numeric(SELECT_OUTCOME)
    )
  
  selected_data <- data %>% filter(STRATEGY == "*") %>% arrange(DATE)
  if (nrow(selected_data) == 0) next
  
  # Dynamic date range
  start_date <- min(selected_data$DATE, na.rm = TRUE)
  end_date <- max(selected_data$DATE, na.rm = TRUE)
  
  # Summary table
  summary_row <- selected_data %>%
    summarise(
        SPORT = sport,
        TOTAL_PICKS = n(),
        WINS = sum(SELECT_OUTCOME > 0, na.rm = TRUE),
        LOSSES = sum(SELECT_OUTCOME == -100, na.rm = TRUE),
        NET_PROFIT = round(sum(SELECT_OUTCOME, na.rm = TRUE), 2)
    ) %>%
    mutate(
        WIN_RATE = round(WINS / (WINS + LOSSES), 3),
        AVG_RETURN = round(NET_PROFIT / (WINS + LOSSES), 2)
    )
  all_results <- bind_rows(all_results, summary_row)
  
  # Graph with scaling by sports
  size_scale_func <- get_size_scale(sport)
  selected_data <- selected_data %>%
    mutate(SIZE = sapply(SELECT_DIFF, size_scale_func))
  
  plot <- ggplot(selected_data, aes(x = DATE)) +
    geom_point(
      aes(
        y = SELECT_DIFF,
        color = ifelse(SELECT_DIFF > 0, "green", "red"),
        size = SIZE
      ),
      alpha = 0.6
    ) +
    labs(
      title = paste(sport, "Selective Strategy Results"),
      x = "Date", y = "Score Difference"
    ) +
    scale_x_date(
      date_labels = "%b",
      date_breaks = "1 month"
    ) +
    coord_cartesian(xlim = c(start_date, end_date)) +
    scale_color_identity() +
    theme_minimal() +
    theme(
      legend.position = "none",
      axis.text.x = element_text(angle = 45)
    )
  print(plot)
}

# Combined results table
print(as.data.frame(all_results), row.names = FALSE)